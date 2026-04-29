#pragma once

//---Заголовочные файлы---//
#include <stm32f030x6.h>
//#include <stdio.h>

#include "UART.h"

/* Константы */
enum 
{
   ADC_SAMPLE = 3,                            /* 000: 1.5 ADC clock cycles
                                                001: 7.5 ADC clock cycles
                                                010: 13.5 ADC clock cycles
                                                011: 28.5 ADC clock cycles
                                                100: 41.5 ADC clock cycles
                                                101: 55.5 ADC clock cycles
                                                110: 71.5 ADC clock cycles
                                                111: 239.5 ADC clock cycles
                                             */
   TIM14_PRESCALER =  48 ,                // предделитель таймера TIM14 (fCK_PSC / (PSC[15:0] + 1))
   TIM14_PERIOD = 1000,                      // период счета таймера TIM14
};

//---Прототипы функций---//
 void battery_init(void);
 void ADC2UART(void);
 uint16_t battery_pro(void);
