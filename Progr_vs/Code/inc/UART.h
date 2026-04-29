#pragma once

//---Заголовочные файлы---//
#include <stm32f030x6.h>
#include <string.h>
#include <stdio.h>

#include <led_test.h>
/* Константы */

enum 
{
   FCK_UART1 = 48000000U,                    // частота тактирования UART1
   LEN_BUFF = 5U,                           // размер приёмного буфера UART1
   BAUDRATE = 115200                         // скорость обмена

};

//---Прототипы функций---//
void UART_init(void);
void UART1_send_byte(uint8_t byte);
void UART1_send_string(char *string);
