#pragma once

//---Заголовочные файлы---//
#include <stm32f030x6.h>
#include <stdio.h>

#include "UART.h"

/* Константы */
enum 
{
   SPI_BAUD = 3,        /*
                           000: fPCLK/2
                           001: fPCLK/4
                           010: fPCLK/8
                           011: fPCLK/16
                           100: fPCLK/32
                           101: fPCLK/64
                           110: fPCLK/128
                           111: fPCLK/256
                        */

};

//---Прототипы функций---//
void max_init(void);
void SPI_TX(void);
float get_temperature(void);
float get_internal_temperature(void);
