#pragma once

//---Заголовочные файлы---//
#include <stm32f030x6.h>
#include <fonts.h>


/* Константы */
enum 
{
   DNF = 7,                                           /*These bits are used to configure the digital noise filter on SDA and SCL input. The digital filter 
                                                      will filter spikes with a length of up to DNF[3:0] * tI2CCLK
                                                      0000: Digital filter disabled 
                                                      0001: Digital filter enabled and filtering capability up to 1 tI2CCLK
                                                      ...
                                                      1111: digital filter enabled and filtering capability up to15 tI2CCLK*/

   PRESC = 7U,                                        // предделитель для определения периода тактирования I2C tprec = (PRESC+1)*ti2cclk
   SCLDEL = 1U,                                       // установка задержки для синхронизации SCL tscldel = (SCLDEL+1)*tpresc
   SDADEL = 1U,                                       // установка задержки для синхронизации SDA tsdadel = (SDADEL+1)*tpresc
   SCLH = 5U,                                         // длительность высокого уровня на линии тактового сигнала SCL tsclh = (SCLH+1)*tpresc
   SCLL = 5U,                                         // длительность низкого уровня на линии тактового сигнала SCL tscll = (SCLL+1)*tpresc

   DISP_WIDTH = 128U,                                 // ширина дисплея в пикселях
   DISP_HEIGHT = 32U,                                 // высота дисплея в пикселях

   LEN_BUF_I2C = 129U,                                  // размер буфера передачи
   LEN_BUF = (DISP_HEIGHT >> 3) * DISP_WIDTH,         // размер буфера обновления
   NUM_BYTE_SERV = (DISP_HEIGHT >> 3),                // число служебных байт в буфере дисплея
   SADD_MASK = 0xFEU,                                 // маска записи адреса передачи
   
   DISP_ADDR = 0x3CU,                                 // адрес дисплея

   COM = 0x80U,                                       // контрольный байт команды
   DATA = 0xC0U,                                      // контрольный байт данных
   DATA_STREAM = 0x40U,                              // контрольный байт потока данных

};

typedef enum 
{
   COLOR_BLACK = 0x00,
   COLOR_WHITE = 0x01,
   FILL_WHITE = 0xFF
} disp_color_t;

//---Прототипы функций---//
uint8_t display_init(void);
void display_fill(uint8_t color);
void display_update();
void goto_XY(uint16_t x, uint16_t y);
char out_sym(char sym, FontDef_t *font, disp_color_t color);
char out_str(char *str, FontDef_t *font, disp_color_t color);


