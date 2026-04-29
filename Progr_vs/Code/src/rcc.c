#include "rcc.h"

//---Переменные--------------------------------------------------------------------------------------------------------------------------
//---Функции-----------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------
// Функция инициализации системы тактирования
//---------------------------------------------------------------------------------------------------------------------------------------
void clock_init(void)
{
    
    RCC -> CR |= RCC_CR_HSEON;                                          // включение внешнего кварца
    while(!(RCC -> CR & RCC_CR_HSERDY));                                // ожидание флага готовности внешнего кварца

    FLASH -> ACR |= FLASH_ACR_PRFTBE|FLASH_ACR_LATENCY;                 /* включение prefetch буфера, настройка доступа к флеш памяти
                                                                        для системной частоты 48МГц */

    RCC -> CFGR2 |= RCC_CFGR2_PREDIV_DIV2;                              // предделитель на входе HSE /2

    RCC -> CFGR &= ~ RCC_CFGR_PLLMUL;                                   // обнуление регистров настройки PLL
    RCC -> CFGR &= ~ RCC_CFGR_PLLXTPRE; 
    RCC -> CFGR &= ~ RCC_CFGR_PLLSRC;   

    RCC -> CFGR |= RCC_CFGR_PLLSRC_HSE_PREDIV;                          // источник сигнала PLL - HSE (внешний кварц)
    RCC -> CFGR |= RCC_CFGR_PLLXTPRE_HSE_PREDIV_DIV2;                   // нет делителя PLL/HSE
    RCC -> CFGR |= RCC_CFGR_PLLMUL12;                                   // коэффициент умножения PLL = 12

    RCC -> CR |= RCC_CR_PLLON;                                          // включение PLL
    while (!(RCC -> CR & RCC_CR_PLLRDY));                               // ожидание флага готовности PLL

    RCC -> CFGR |= RCC_CFGR_HPRE_DIV1;                                  // нет делителя на шине AHB
    RCC -> CFGR |= RCC_CFGR_PPRE_DIV1;                                  // нет делителя на шине APB

    RCC -> CFGR &= ~RCC_CFGR_SW;                                        // обнуление регистров выбора источника тактирования 
    RCC -> CFGR |= RCC_CFGR_SW_PLL;                                     // PLL выбран источником тактирования системной шины
    while((RCC -> CFGR & RCC_CFGR_SWS_PLL) != RCC_CFGR_SWS_PLL);        // ожидание флага готовности PLL как источника SYSCLK         

    /* RCC -> CFGR |= RCC_CFGR_MCO_SYSCLK;                        		// вывод SYSCLK на MCO
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN;                               //включаем тактирование порта A
    RCC -> APB2ENR |= RCC_APB2ENR_AFIOEN;                               // тактирование альтернативных функций
    GPIOA -> CRH |= GPIO_CRH_CNF8_1|GPIO_CRH_MODE8_1|GPIO_CRH_MODE8_1;  // вывод MCO на PA8 */
    
}

