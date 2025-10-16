/*
 * MiniElectromicClock.c
 * Часики на шести индикаторах с ОК АЛС321А1 и RTC DS3231
 * 
 * Created: 22.10.2020 11:49:29
 * Author : AlimovAV
 */ 

//PD0 -> DotL
//PB7 -> DotH
//PD1...7 -> G...A
//PB4 -> K5
//PB5 -> K4
//PC0...PC3 -> K3...K0
//PB0 -> '+'
//PB1 -> '-'
//PB2 -> 'Corr'
//PB3 -> 'Mode'

//Порядок индикаторов (К - катод, Д - десятки, Е - единицы, Ч,М,С - часы/минуты/секунды):
//К3  К2  : К1  К0  : К5  К4
//PB5 PB4 : PC3 PC2 : PC1 PC0
//ДЧ  ЕЧ  : ДМ  ЕМ  : ДС  ЕС

#include "main.h"

#define SQW 6	//вход импульса SQW на PB6

//состояния часов (отображение или корректировка)
#define CLOCKSTATE_SHOW 0
#define CLOCKSTATE_CORR 1

//режимы отображения
#define CLOCKMODE_COMBINED_ALL 0	//комбинированный время, дата, день недели
#define CLOCKMODE_COMBINED 1	//комбинированный время и дата
#define CLOCKMODE_TIME 2	//время
#define CLOCKMODE_DATE 3	//дата
#define CLOCKMODE_DAYOFWEEK 4	//день недели
#define CLOCKMODE_SLEEP 5	//спящий
#define CLOCKMODE_MODE 6	//режим отображения режима отображения

//режимы настройки
#define CLOCKCORR_HOUR 0
#define CLOCKCORR_MIN 1
#define CLOCKCORR_SEC 2
#define CLOCKCORR_DATE 3
#define CLOCKCORR_MONTH 4
#define CLOCKCORR_YEAR 5
#define CLOCKCORR_DAYOFWEEK 6

//кнопки на портах PB0...PB3
#define BUTTONPORT PORTB
#define BUTTON_PIN PINB
#define BUTTON_PLUS_PIN PINB0	//кнопка "Плюс"
#define BUTTON_MINUS_PIN PINB1	//кнопка "Минус"
#define BUTTON_CORR_PIN	PINB2	//кнопка "Корректировка"
#define BUTTON_MODE_PIN PINB3	//кнопка "Режим"

#define BUTTON_INC 201	//инкрементируем счётчик кнопки
#define BUTTON_NOINC 202	//не инкрементируем счётчик кнопки

unsigned char clockState = CLOCKSTATE_SHOW;	//состояние часов (отображение или настройка) (по умлочанию SHOW)

unsigned char clockGeneralMode = CLOCKMODE_COMBINED_ALL;	//общий режим отображения (по умолчанию комбинированный)
unsigned char clockSubMode = CLOCKMODE_TIME;	//подрежим отображения (по умолчанию время)

unsigned char clockCorr;	//общий режим настройки (группа)

//Конфигурация портов ввода-вывода
void configGPIO()
{
	DDRD = 0xFF;	//устанавливаем весь порт D на выход
	DDRC |= 0b00001111;	//устанавливаем на выход PC0-PC3, остальные биты не изменяем
	//DDRB = 0b10110000;	//устанавливаем на выход PB7, PB5, PB4; устанавливаем на вход PB0-PB3, PB6 
	//PORTB = 0b00001111;	//подтягиваем резисторы к PB0-PB3, на выходах PB7, PB5, PB4 устанавливаем ноль, PB6 отключен
	PORTC &= ~(0b00001111);	//устанавливаем значение 0 на выходах  PC0...PC3
}

//Конфигурация таймеров
void configTimers()
{
	//конфигурирование таймера 1 (для динамической индикации) (400 Гц)
	TCCR1B |= (1<<WGM12); // устанавливаем режим СТС (сброс по совпадению)
	TIMSK |= (1<<OCIE1A); //устанавливаем бит разрешения прерывания первого счетчика по совпадению с OCR1A(H и L)
	OCR1AH = 0b00001001;	//число для сравнения (нужно подобрать такое, чтобы не мерцали индикаторы)
	OCR1AL = 0b11000100;
	TCCR1B |= (1<<CS11); //установим делитель на 8
	
	//конифгурирование таймера0 для обработки нажатия кнопок
	TCCR0 |= (1<<CS02)|(1<<CS00);	//делитель на 1024
	TIMSK |= (1<<TOIE0);	//разрешаем прерывания по переполнению
}

void ClockShow(unsigned char cSM)	//работа с подрежимами отображения
{
	cSM = clockSubMode;
	switch (cSM)
	{
		case CLOCKMODE_TIME:	//если выбран режим отображения времени
			ledPrint(hour*10000+min*100+sec, CLOCKMODE_TIME);	//выводим время на индикаторы
			break;
		case CLOCKMODE_DATE:	//если выбран режим отображения даты
			ledPrint(date*10000+month*100+year, CLOCKMODE_DATE);	//выводим дату
			break;
		case CLOCKMODE_DAYOFWEEK:	//если выбран режим отображения дня недели
			ledPrint(day, CLOCKMODE_DAYOFWEEK);
			break;
	}
}	  

void ClockShowGeneral(unsigned char clockGeneralMode)	//функция для работы с часами в состоянии SHOW
{
	switch (clockGeneralMode)
	{
		case CLOCKMODE_TIME:	//если выбран режим отображения времени
			clockSubMode = CLOCKMODE_TIME;
			ClockShow(clockSubMode);	//устанавливаем подрежим часов в режим отображения времени
			break;
		case CLOCKMODE_DATE:	//если выбран режим отображения даты
			clockSubMode = CLOCKMODE_DATE;
			ClockShow(clockSubMode);	//устанавливаем подрежим часов в режим отображения даты
			break;
		case CLOCKMODE_DAYOFWEEK:	//если выбран режим отображения дня недели
			clockSubMode = CLOCKMODE_DAYOFWEEK;
			ClockShow(clockSubMode);	//устанавливаем подрежим часов в режим отображения дня недели
			break;
		case CLOCKMODE_SLEEP:	//если выбран режим сна
			clockSubMode = CLOCKMODE_SLEEP;
			ClockShow(clockSubMode);
			break;
		case CLOCKMODE_COMBINED_ALL:	//если выбран комбинированный режим отображения даты, времени и дня недели
			if (sec < 30 || sec > 50)	//если секунды меньше 30 или больше 50, показываем время
			{
				clockSubMode = CLOCKMODE_TIME;
				ClockShow(clockSubMode);	
			}
			else if (sec < 40)	//если секунды больше 30 и меньше 40 показываем дату
			{
				clockSubMode = CLOCKMODE_DATE;
				ClockShow(clockSubMode);	
			}
			else	//если секунды  больше 40 но меньше 50, показываем день недели
			{
				clockSubMode = CLOCKMODE_DAYOFWEEK;
				ClockShow(clockSubMode);	
			}
			break;

		case CLOCKMODE_COMBINED:	//если выбран комбинированный режим отображения даты и времени
			if (sec < 25 || sec > 35)	//если секунды меньше 25 или больше 35, показываем время
			{
				clockSubMode = CLOCKMODE_TIME;
				ClockShow(clockSubMode);
			}
			else	//если секунды больше 25 и меньше 35 показываем дату
			{
				clockSubMode = CLOCKMODE_DATE;
				ClockShow(clockSubMode);
			}	
			break;
	}
}

void ClockCorr()	//функция для работы с часами в состоянии CORR
{
	if (clockCorr == CLOCKCORR_DAYOFWEEK) ledPrint(day, CLOCKMODE_DAYOFWEEK);
	else if (clockCorr == CLOCKCORR_DATE || clockCorr == CLOCKCORR_MONTH || clockCorr == CLOCKCORR_YEAR) ledPrint(date*10000+month*100+year, CLOCKMODE_DATE);
	else ledPrint(hour*10000+min*100+sec, CLOCKMODE_TIME);
}

int main(void)
{		
	configGPIO();	//конфигурируем порты
	configTimers(); //конфигурируем таймеры
	sei();	//разрешаем прерывания
	USART_Ini(8);
	TWI_Init();	//инициализируем интерфейс TWI	
	SQW_Enable();	//включим генерацию сигнала на выводе SQW RTC DS3231 с частотой 1 Гц
	//USART_Transmit(TWSR);
	
	buttonModeCnt = 0;
	buttonModeInc = BUTTON_NOINC;
	clockCorr = CLOCKCORR_HOUR;
	
	//RTC3231_WriteHours(6);
	
	TWI_StartCondition();
	TWI_SendByte(0b11010000);
	TWI_SendByte(0);
	TWI_SendByte(RTC_ConvertFromBinDec(2)); //секунды
	TWI_SendByte(RTC_ConvertFromBinDec(7)); //минуты
	TWI_SendByte(RTC_ConvertFromBinDec(8)); //часы
	TWI_SendByte(RTC_ConvertFromBinDec(5)); //день недели
	TWI_SendByte(RTC_ConvertFromBinDec(2)); //дата
	TWI_SendByte(RTC_ConvertFromBinDec(1)); //месяц
	TWI_SendByte(RTC_ConvertFromBinDec(6)); //год
	TWI_StopCondition();	
	
    while (1) 
    {	
		USART_Transmit('O');	//передаем "Ok!"
		USART_Transmit('k');
		USART_Transmit('!');
		USART_Transmit(0x0d);	//переход в начало строки
		USART_Transmit(0x0a);	//переход на нову строку
		_delay_ms(300);
		//читаем время из DS3231
		/*TWI_SendByteByADDR(0, 0b11010000);	//переходим на адрес 0
		//_delay_ms(300);
		TWI_StartCondition();
		TWI_SendByte(0b11010001); //отправим в устройство бит чтения
		sec = TWI_ReadByte();
		min = TWI_ReadByte();
		hour = TWI_ReadByte();
		day = TWI_ReadByte();
		date = TWI_ReadByte();
		month = TWI_ReadByte();
		year = TWI_ReadLastByte();
		TWI_StopCondition();
		//преобразовываем считанное время в десятичный формат
		sec = RTC_ConvertFromDec(sec); //Преобразуем в десятичный формат
		min = RTC_ConvertFromDec(min); //Преобразуем в десятичный формат
		hour = RTC_ConvertFromDec(hour); //Преобразуем в десятичный формат
		day = RTC_ConvertFromDec(day); //Преобразуем в десятичный формат
		year = RTC_ConvertFromDec(year); //Преобразуем в десятичный формат
		month = RTC_ConvertFromDec(month); //Преобразуем в десятичный формат
		date = RTC_ConvertFromDec(date); //Преобразуем в десятичный формат		*/

		//считываем время и дату из микросхемы RTC DS3231
		/*sec = RTC_ConvertFromDec(RTC3231_ReadSeconds()); //Преобразуем в десятичный формат
		min = RTC_ConvertFromDec(RTC3231_ReadMinutes()); //Преобразуем в десятичный формат
		hour = RTC_ConvertFromDec(RTC3231_ReadHours()); //Преобразуем в десятичный формат
		day = RTC_ConvertFromDec(RTC3231_ReadDayOfWeek()); //Преобразуем в десятичный формат
		year = RTC_ConvertFromDec(RTC3231_ReadYear()); //Преобразуем в десятичный формат
		month = RTC_ConvertFromDec(RTC3231_ReadMonth()); //Преобразуем в десятичный формат
		date = RTC_ConvertFromDec(RTC3231_ReadDate()); //Преобразуем в десятичный формат*/
		
		/*USART_Transmit(date/10+0x30);//Преобразуем число в код числа
		USART_Transmit(date%10+0x30);//Преобразуем число в код числа
		USART_Transmit('.');
		USART_Transmit(month/10+0x30);//Преобразуем число в код числа
		USART_Transmit(month%10+0x30);//Преобразуем число в код числа
		USART_Transmit('.');
		USART_Transmit(year/10+0x30);//Преобразуем число в код числа
		USART_Transmit(year%10+0x30);//Преобразуем число в код числа
		USART_Transmit(' ');
		USART_Transmit('-');
		USART_Transmit(day+0x30);//Преобразуем число в код числа
		USART_Transmit('-');
		USART_Transmit(' ');
		USART_Transmit(' ');
		USART_Transmit(hour/10+0x30);//Преобразуем число в код числа
		USART_Transmit(hour%10+0x30);//Преобразуем число в код числа
		USART_Transmit(':');
		USART_Transmit(min/10+0x30);//Преобразуем число в код числа
		USART_Transmit(min%10+0x30);//Преобразуем число в код числа
		USART_Transmit(':');
		USART_Transmit(sec/10+0x30);//Преобразуем число в код числа
		USART_Transmit(sec%10+0x30);//Преобразуем число в код числа
		USART_Transmit(0x0d);//переход в начало строки
		USART_Transmit(0x0a);//перевод каретки*/
		
		//ledPrint(hour*10000+min*100+sec, CLOCKMODE_TIME);
	
		//работа с режимами и состояниями часов
		/*if (clockState == CLOCKSTATE_SHOW) 
		{
			ClockShowGeneral(clockGeneralMode);
		}
		else if (clockState == CLOCKSTATE_CORR ) 
		{
			ClockCorr();
		}*/
		
		//if (clockState == CLOCKSTATE_CORR) ledPrint(1111, CLOCKMODE_DATE);
		//ledPrint(clockGeneralMode, CLOCKMODE_DATE);
		
		/*if (buttonModeInc==BUTTON_INC) ledPrint(111111, CLOCKMODE_DATE);
		else ledPrint(000000, CLOCKMODE_DATE);*/
		//_delay_ms(50);
    }
}