#pragma once

//---Заголовочные файлы---//
#include <stm32f030x6.h>

/* Константы */
enum 
{
   TIM16_PRESCALER =  48U,                         // предделитель таймера TIM16 (fCK_PSC / (PSC[15:0] + 1))
   TIM16_PERIOD = 1000U,                           // период счета таймера TIM16

   TIME_LED_ON = 0U,                               // время начала состояния LED_ON в мс
   TIME_LED_OFF = TIME_LED_ON + 50U,               // время начала состояния LED_OFF в мс
   TIME_MAX_READ = TIME_LED_OFF + 50U,            // время начала состояния MAX_READ в мс
   TIME_DISPLAY_UPDATE = TIME_MAX_READ + 50U,     // время начала состояния DISPLAY_UPDATE в мс
   TIME_IDLE_START = TIME_DISPLAY_UPDATE + 50U,   // время начала цикла в мс, может не использоваться.
   TIME_IDLE_STOP = TIME_IDLE_START + 10U          // время окончания цикла в мс, может не использоваться.
};

typedef enum
{
   LED_ON,
   LED_OFF,
   MAX_READ,
   DISPLAY_UPDATE,
   IDLE
    
}STATE_t;

//---Прототипы функций---//
void SM_init(void);
STATE_t get_state(void);
void state_IDLE(void);

