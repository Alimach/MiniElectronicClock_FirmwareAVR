#ifndef LED_H_
#define LED_H_

#include "main.h"

void SegmentChar(unsigned char segm);	// Вывод цифры от 0 до 9 на сегмент
void ledPrint(unsigned long number, unsigned char clockMode);	//принимает число и разбивает его на соответсвующие разряды индикатора
void ledPrintTime(unsigned char seconds, unsigned char minutes, unsigned char hours);	//вывод врмени
void LedPrintDayOfWeek (unsigned char day);	//вывод дня недели
void LedSleep ();	//отключение всех индикаторов
ISR (TIMER1_COMPA_vect);	// Динамическая индикация по таймеру

#endif /* LED_H_ */