#include "rtc3231.h"

//режимы настройки
#define CLOCKCORR_HOUR 0
#define CLOCKCORR_MIN 1
#define CLOCKCORR_SEC 2
#define CLOCKCORR_DATE 3
#define CLOCKCORR_MONTH 4
#define CLOCKCORR_YEAR 5
#define CLOCKCORR_DAYOFWEEK 6

//направления изменения значения в часах (увеличивать или уменьшать)
#define DIRECTIONPLUS 0
#define DIRECTIONMINUS 1

//unsigned char clockCorr;	//режим корректировки

unsigned char RTC_ConvertFromBinDec(unsigned char c)	//перевод в двоично-десятичный формат
{
	unsigned char ch = ((c/10)<<4)|(c%10);	
	return ch;
}

unsigned char RTC_ConvertFromDec(unsigned char c)	//перевод в десятичный формат
{
	unsigned char ch = ((c>>4)*10+(0b00001111&c));
	return ch;
}

void SQW_Enable()	//включение SQW на DS3231 с частотой 1ГЦ
{
	//TWI_SendByteByADDR(0x0E, 0b11010000);	//переходим на адрес 0x0E микросхемы 3231, к которой обращаемся по ее адресу в режиме записи (0b11010000)
	TWI_StartCondition();
	TWI_SendByte(0b11010000);
	TWI_SendByte(0x0E);//Переходим на 0x07
	TWI_SendByte(0b01000000); //включим SQW
	TWI_StopCondition();
}

unsigned char RTC3231_ReadSeconds()	//чтение секунд
{
	unsigned char seconds = 0;
	TWI_SendByteByADDR(0, 0b11010000);	//переходим на адрес 0
	TWI_StartCondition();
	TWI_SendByte(0b11010001); //отправим в устройство бит чтения
	seconds = TWI_ReadByte();	//читаем значение секунд
	return seconds;
}

unsigned char RTC3231_ReadMinutes()	//чтение минут
{
	unsigned char minutes = 0;
	TWI_SendByteByADDR(1, 0b11010000);	//переходим на адрес 1
	TWI_StartCondition();
	TWI_SendByte(0b11010001); //отправим в устройство бит чтения
	minutes = TWI_ReadByte();	//читаем значение минут
	return minutes;
}

unsigned char RTC3231_ReadHours()	//чтение часов
{
	unsigned char hours = 0;
	TWI_SendByteByADDR(2, 0b11010000);	//переходим на адрес 2
	TWI_StartCondition();
	TWI_SendByte(0b11010001); //отправим в устройство бит чтения
	hours = TWI_ReadByte();	//читаем значение часов
	return hours;
}

unsigned char RTC3231_ReadDayOfWeek()	//чтение дня недели
{
	unsigned char dayOfWeek = 0;
	TWI_SendByteByADDR(3, 0b11010000);	//переходим на адрес 3
	TWI_StartCondition();
	TWI_SendByte(0b11010001); //отправим в устройство бит чтения
	dayOfWeek = TWI_ReadByte();	//читаем значение дня недели
	return dayOfWeek;
}

unsigned char RTC3231_ReadDate()	//чтение даты
{
	unsigned char date = 0;
	TWI_SendByteByADDR(4, 0b11010000);	//переходим на адрес 4
	TWI_StartCondition();
	TWI_SendByte(0b11010001); //отправим в устройство бит чтения
	date = TWI_ReadByte();	//читаем значение даты
	return date;
}

unsigned char RTC3231_ReadMonth()	//чтение месяца
{
	unsigned char month = 0;
	TWI_SendByteByADDR(5, 0b11010000);	//переходим на адрес 5
	TWI_StartCondition();
	TWI_SendByte(0b11010001); //отправим в устройство бит чтения
	month = TWI_ReadByte();	//читаем значение месяца
	return month;
}

unsigned char RTC3231_ReadYear()	//чтение года
{
	unsigned char year = 0;
	TWI_SendByteByADDR(6, 0b11010000);	//переходим на адрес 6
	TWI_StartCondition();
	TWI_SendByte(0b11010001); //отправим в устройство бит чтения
	year = TWI_ReadByte();	//читаем значение года
	return year;
}

void ModifyRTC(unsigned char clockCorr, unsigned char direction)	//установка времени/даты/дня недели
{
	//clockCorr - режим настройки
	//direction - направление изменения (увеличивать или уменьшать значение)
	TWI_StartCondition();
	TWI_SendByte(0b11010000);	//обращаемся к DS3231 в режиме записи
	switch (direction)	//режим корректировки
	{
		case DIRECTIONPLUS:	//если увеличиваем
			switch (clockCorr)
			{
				case CLOCKCORR_HOUR:	//часы +
					TWI_SendByte(0x02);
					if (hour < 23) TWI_SendByte(RTC_ConvertFromBinDec(hour++));
					else TWI_SendByte(RTC_ConvertFromBinDec(0));					
					break;
					
			}
			break;
			
		case DIRECTIONMINUS:	//если уменьшаем
			switch (clockCorr)
			{
				case CLOCKCORR_HOUR:	//часы -
					TWI_SendByte(0x02);
					if (hour > 0) TWI_SendByte(RTC_ConvertFromBinDec(hour--));
					else TWI_SendByte(RTC_ConvertFromBinDec(23));
					break;
				
			}
			break;			
	}
	TWI_StopCondition();
}

void RTC3231_WriteHours(unsigned char h)	//запись часов
{
	TWI_StartCondition();
	TWI_SendByte(0b11010000);
	TWI_SendByte(0x02);
	TWI_SendByte(RTC_ConvertFromBinDec(h));
	TWI_StopCondition();
	/*unsigned char hours = 0;
	TWI_SendByteByADDR(2, 0b11010000);	//переходим на адрес 2
	TWI_StartCondition();
	TWI_SendByte(0b11010001); //отправим в устройство бит чтения
	hours = TWI_ReadByte();	//читаем значение часов
	return hours;*/
}