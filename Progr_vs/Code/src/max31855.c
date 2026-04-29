#include "max31855.h"
//---Переменные--------------------------------------------------------------------------------------------------------------------------
volatile uint8_t len_word = 0;                      // число байт для передачи/приёма по SPI
volatile uint8_t index_word = 0;
volatile uint8_t index_rx = 0;
volatile uint16_t *data_array;
uint16_t SPI_TX_array[2] = {0xFFFF,0xFFFF};
uint16_t SPI_RX_array[5];                           // буфер приема данных от MAX
char SPI_RX_8bit[5];

float temperature = 0;                           // преобразованное значение температуры
float internal_temperature = 0;                  // преобразованное значение внутренней температуры MAX31855

//char string_deb[20];

volatile struct state_type
{
    unsigned tx_fin: 1;                    // флаг окончания передачи: "0" - передача идет, "1" - передача окончена.
    unsigned rx_fin: 1;                    // флаг окончания приема: "0" - прием идет, "1" - прием окончен.

} SPI_flag;

//---Функции-----------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------
// Функция инициализации MAX31855
//---------------------------------------------------------------------------------------------------------------------------------------
 void max_init(void)
 {
    RCC -> APB2ENR |= RCC_APB2ENR_SPI1EN;                                        // включаем тактирование SPI
    RCC -> AHBENR |= RCC_AHBENR_GPIOAEN;                                         // включаем тактирование порта А

     //*** PA5 - SCK, PA6 - MISO, PA7 - MOSI***/

    GPIOA -> MODER |= GPIO_MODER_MODER5_1;                                      // PA5 - альтернативный push-pull
    GPIOA -> MODER &= ~GPIO_MODER_MODER5_0;
    GPIOA -> OTYPER &= ~GPIO_OTYPER_OT_5;
    GPIOA -> OSPEEDR |= GPIO_OSPEEDER_OSPEEDR5;                                 // highspeed вывод
    GPIOA -> AFR[0] |= (GPIO_AFRL_AFRL5) & (0x0U << GPIO_AFRL_AFRL5_Pos);       // маппинг SPI_CK на PA5

    GPIOA -> MODER |= GPIO_MODER_MODER6_1;                                      // PA5 - альтернативный push-pull
    GPIOA -> MODER &= ~GPIO_MODER_MODER6_0;
    GPIOA -> OTYPER &= ~GPIO_OTYPER_OT_6;
    GPIOA -> OSPEEDR |= GPIO_OSPEEDER_OSPEEDR6;                                 // highspeed вывод
    GPIOA -> AFR[0] |= (GPIO_AFRL_AFRL6) & (0x0U << GPIO_AFRL_AFRL6_Pos);       // маппинг SPI_MISO на PA6

    GPIOA -> MODER |= GPIO_MODER_MODER7_1;                                      // PA5 - альтернативный push-pull
    GPIOA -> MODER &= ~GPIO_MODER_MODER7_0;
    GPIOA -> OTYPER &= ~GPIO_OTYPER_OT_7;
    GPIOA -> OSPEEDR |= GPIO_OSPEEDER_OSPEEDR7;                                 // highspeed вывод
    GPIOA -> AFR[0] |= (GPIO_AFRL_AFRL7) & (0x0U << GPIO_AFRL_AFRL7_Pos);       // маппинг SPI_MISO на PA6

    // CS
    GPIOA -> MODER |= GPIO_MODER_MODER4_0;                                      // PA4 - выход
    GPIOA -> OTYPER &= ~GPIO_OTYPER_OT_4;                                       // PA4 - push-pull
    GPIOA -> OSPEEDR |= GPIO_OSPEEDER_OSPEEDR4;                                 // PA4 - high speed

    /* Параметры SPI */

    SPI1 -> CR1 |= SPI_CR1_SSM;                                                 // включаем режим программного управления CS
    SPI1 -> CR1 |= SPI_CR1_SSI;                                                 // разрешение использования ноги NSS в виде GPIO
    SPI1 -> CR1 &= ~SPI_CR1_LSBFIRST;                                           // первым идет старший байт
    SPI1 -> CR1 |= SPI_CR1_BR_1|SPI_CR1_BR_0;                                   // частота SPI - Fclk/16
    SPI1 -> CR1 |= SPI_CR1_MSTR;                                                // мк - мастер

    // параметры фазы и полярности считывания
    SPI1 -> CR1 &= ~SPI_CR1_CPOL;                                               // 0
    SPI1 -> CR1 &= ~SPI_CR1_CPHA;                                               // 0

    SPI1 -> CR2 |= SPI_CR2_FRXTH;           
    SPI1 -> CR2 |= SPI_CR2_DS_3|SPI_CR2_DS_2|SPI_CR2_DS_1|SPI_CR2_DS_0;         //  16 бит SPI

    NVIC_EnableIRQ(SPI1_IRQn);                                                  // разрешение прерываний

    SPI1 -> CR1 |= SPI_CR1_SPE;                                                 // разрешение SPI

 }

//---------------------------------------------------------------------------------------------------------------------------------------
// Функция управления CS
//--- аргумент: state - требуемое состояние CS
//---------------------------------------------------------------------------------------------------------------------------------------
void control_CS(uint8_t state)
{
    if(state)
    {
        GPIOA -> BSRR |= GPIO_BSRR_BS_4;
            }
    else
    {
        GPIOA -> BSRR |= GPIO_BSRR_BR_4;
    }
}

//---------------------------------------------------------------------------------------------------------------------------------------
// Функция старта передачи с прерываниями
//---------------------------------------------------------------------------------------------------------------------------------------
void SPI_TX_data (uint16_t *data, uint8_t len)
{
    while(SPI1 -> SR & SPI_SR_BSY);

    index_word = 0;
    index_rx = 0;
    len_word = len;
    data_array = data;
    SPI_flag.tx_fin = 0;
    SPI_flag.rx_fin = 0;
    control_CS(0);                               // вкл. CS
    SPI1 -> CR2 |= SPI_CR2_TXEIE;                // разрешаем прерывание по передаче
    SPI1 -> CR2 |= SPI_CR2_RXNEIE;               // разрешаем прерывание по приему


}

//---------------------------------------------------------------------------------------------------------------------------------------
// Функция преобразования и вывода принятого по SPI массива
//---------------------------------------------------------------------------------------------------------------------------------------
void array16_to_8(void)
{
    SPI_RX_8bit[1] = (uint8_t)SPI_RX_array[0];
    SPI_RX_8bit[0] = (uint8_t)(SPI_RX_array[0] >> 8);
    SPI_RX_8bit[3] = (uint8_t)SPI_RX_array[1];
    SPI_RX_8bit[2] = (uint8_t)(SPI_RX_array[1] >> 8);

    temperature = ((float)(SPI_RX_array[0] >> 2)/4);
    internal_temperature = ((float)(SPI_RX_array[1] >> 4)/16);

    //sprintf(string_deb, "T1=  %3.0f Ti= %3.0f\n", temperature, internal_temperature);
    //sprintf(string_deb, "T1=  %3.0f\n", temperature);
    //UART1_send_string(string_deb);
}

//---------------------------------------------------------------------------------------------------------------------------------------
// Функция обмена
//---------------------------------------------------------------------------------------------------------------------------------------
void SPI_TX(void)
{
    SPI_TX_data(SPI_TX_array,2);
    array16_to_8();
}

//---------------------------------------------------------------------------------------------------------------------------------------
// Функция выдачи температуры
//---------------------------------------------------------------------------------------------------------------------------------------
float get_temperature(void)
{
    return temperature;
}
//---------------------------------------------------------------------------------------------------------------------------------------
// Функция выдачи внутренней температуры
//---------------------------------------------------------------------------------------------------------------------------------------
float get_internal_temperature(void)
{
    return internal_temperature;
}

//********************************************
// Обработчик перерывания SPI
//********************************************
void SPI1_IRQHandler(void)
{
    if((SPI1 -> SR & SPI_SR_RXNE) && (SPI_flag.rx_fin ==0))
    {
        if(index_rx >= 2)
        {
            SPI_flag.rx_fin = 1;
        }
        SPI_RX_array[index_rx] = SPI1 -> DR;
        index_rx++;
    }
    
    if(!(SPI1 -> SR & SPI_SR_BSY))
    {
        if(SPI_flag.tx_fin == 1)
        {
            control_CS(1);
            SPI1 -> CR2 &= ~SPI_CR2_TXEIE;                          // если да запрещаем прерывание по передаче
        }
        else
        {
            SPI1 -> DR = data_array[index_word];                    // Записываем новое значение в DR

            index_word++;                                           // увеличиваем счетчик переданных байт на единицу

            if(index_word >= len_word)                              // все ли передано?
            {
                SPI_flag.tx_fin = 1;
            }
        }
    }
}
