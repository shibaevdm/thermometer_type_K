//---Заголовочные файлы-------------------------------------------------------------------------
#include "main.h"

//---Define-------------------------------------------------------------------------------------

//---Переменные---------------------------------------------------------------------------------
float temp = 0;
float intern_temp = 0;
uint16_t vbat = 0;

char str[15];

//---Прототипы функций--------------------------------------------------------------------------

//---Прототипы задач (ОС)-----------------------------------------------------------------------
//---Очереди------------------------------------------------------------------------------------

//---main---------------------------------------------------------------------------------------
 int main(void)
{   
//---Инициализация------------------------------------------------------------------------------
    clock_init();
    SM_init();
    led_gpio_init();
    UART_init();
    battery_init();
    max_init();
    display_init();
    UART1_send_string("Ready\n");

    while (1)
    {
        switch (get_state())
        {
            case LED_ON:
            {
                led_control(LED1,ON);
                state_IDLE();
            }
            break;
            case LED_OFF:
            {
                led_control(LED1,OFF);
                state_IDLE();
            }
            break;
            case MAX_READ:
            {
                SPI_TX();
                state_IDLE();
            }
            break;
            case DISPLAY_UPDATE:
            {
                
                temp = get_temperature();
                sprintf(str, "%3u",(uint8_t)temp);
                display_fill(COLOR_BLACK);
                goto_XY(0,3);
                out_str(str, &Font_16x26, COLOR_WHITE);

                goto_XY(50,0);
                out_str("o", &Font_7x10, COLOR_WHITE);

                intern_temp = get_internal_temperature();
                sprintf(str, "Ti=%2u",(uint8_t)intern_temp);
                goto_XY(70,0);
                out_str(str, &Font_7x10, COLOR_WHITE);

                vbat = battery_pro();
                sprintf(str, "Vbat=%3u",vbat);
                goto_XY(70,16);
                out_str(str, &Font_7x10, COLOR_WHITE);

                display_update();

                state_IDLE(); 
            }
            break;
            case IDLE:
            {
                //UART1_send_string("IDLE\n");    
            }
            break;
            default:
            {

            }
        }

    }
}
