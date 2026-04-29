#pragma once

//---Заголовочные файлы---//
#include <stm32f030x6.h>

/* Константы */

enum 
{
   LED1 = 1U,                    // номера светодиодов

   ON = 1U,                      // состояния
   OFF = 0U                     
};

//---Прототипы функций---//
void led_gpio_init(void);
void led_control(uint8_t num, uint8_t state);
