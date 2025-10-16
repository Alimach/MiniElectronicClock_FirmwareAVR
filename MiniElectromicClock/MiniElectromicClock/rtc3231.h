#ifndef RTC_H_
#define RTC_H_

#include "main.h"

unsigned char RTC_ConvertFromBinDec(unsigned char c);	//перевод десятичного числа в двоично-десятичное
unsigned char RTC_ConvertFromDec(unsigned char c);	//перевод двоично-десятичного числа в десятичное
void SQW_Enable();
unsigned char RTC3231_ReadSeconds();	//чтение секунд
unsigned char RTC3231_ReadMinutes();	//чтение минут
unsigned char RTC3231_ReadHours();	//чтение часов
unsigned char RTC3231_ReadDayOfWeek();	//чтение дня недели
unsigned char RTC3231_ReadDate();	//чтение даты
unsigned char RTC3231_ReadMonth();	//чтение месяца
unsigned char RTC3231_ReadYear();	//чтение года

void RTC3231_WriteHours(unsigned char h);	//запись часов
void ModifyRTC(unsigned char clockCorr, unsigned char direction);	//установка времени/даты/дня недели

#endif 