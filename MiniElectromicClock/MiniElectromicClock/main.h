#ifndef MAIN_H_
#define MAIN_H_


#define F_CPU 8000000

#include <avr/io.h>
#include <avr/interrupt.h>	//библиотека для работы с прерываниями
#include <util/delay.h>
#include "twi.h"
#include "usart.h"
#include "rtc3231.h"
#include "led.h"
#include "button.h"

// #define BUTTON_PLUS PINB0	//кнопка "Плюс"
// #define BUTTON_MINUS PINB1	//кнопка "Минус"
// #define BUTTON_CORR	PINB2	//кнопка "Корректировка"
// #define BUTTON_MODE PINB3	//кнопка "Режим"

unsigned char sec,min,hour,day,date,month,year;	//переменные для хранения даты

unsigned char clockState;	//состояние часов

unsigned int buttonModeCnt;	//счетчик нажатия кнопки Mode
unsigned char buttonModeInc;

unsigned int buttonCorrCnt;	//счётчик нажатия кнопки Corr
unsigned char buttonCorrInc;

unsigned int buttonPlusCnt;	//счётчик нажатия кнопки Plus
unsigned char buttonPlusInc;

unsigned char clockCorr;	//режим корректировки

#endif