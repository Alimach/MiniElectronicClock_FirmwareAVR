#include "led.h"

//катоды индикаторов
#define indicatorCathode0	3	//катод первого разряда индикаторов (единицы секунд) - на выводе PС3
#define indicatorCathode1 2	//PС2
#define indicatorCathode2 1	//PC1
#define indicatorCathode3 0	//PC0
#define indicatorCathode4 5	//PB5
#define indicatorCathode5 4	//PB4

#define dotH 7	//разделитель верхний на PB7
#define dotL 0	//резделитель нижний на PD0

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

unsigned char secInd1 = 0, secInd2 = 0, minInd1 = 0, minInd2 = 0, hourInd1 = 0, hourInd2 = 0; //цифры разрядов индикатора
unsigned char n_count = 0;	//счётчик для катодов индикаторов

unsigned char clockSubMode;	//режим отображения
extern unsigned char sec;	//подтягиваем глбальную переменную секунд (для мигания двоеточием)
extern unsigned char clockState;
extern unsigned char clockCorr;

// Вывод цифры от 0 до 9 или другого символа на сегмент
void SegmentChar(unsigned char segm)
{
	//Т.к. на PD0 у нас dotL, а на остальных выводах порта D аноды индикаторов,
	//нам нужно при каждом вызове функции SegmentChar зажигать только необходимые аноды, а остальные тушить,
	//но при этом нам нельзя никак влиять на PD0,
	//поэтому каждый раз при вызове функции SegmentChar мы будем принудительно устанавливать в ноль PD1..PD7,
	//но PD0 трогать не будем,
	//а затем в switch включать нужные аноды будем по "или",
	//чтобы не изменять значение PD0 (dotL)
	
	//PORTD &= ~0b11111110;	//устанавливаем в ноль все аноды индикаторов, точку dotL не трогаем
	PORTB &= ~(1<<dotH);	//сбрасываем точку в ноль
	switch(segm)	//зажигаем нужные аноды в соответсвии с выводимой цифрой
	{
		/*case 0: PORTD |= 0b11111100;	break;
		case 1:	PORTD |= 0b01100000;	break;
		case 2:	PORTD |= 0b11011010;	break;
		case 3:	PORTD |= 0b11110010;	break;
		case 4:	PORTD |= 0b01100110;	break;
		case 5:	PORTD |= 0b10110110;	break;
		case 6:	PORTD |= 0b10111110;	break;
		case 7:	PORTD |= 0b11100000;	break;
		case 8:	PORTD |= 0b11111110;	break;
		case 9:	PORTD |= 0b11110110;	break;*/

		case 0: PORTD = 0b11111100;	break;	//цифры от 0 до 9
		case 1:	PORTD = 0b01100000;	break;
		case 2:	PORTD = 0b11011010;	break;
		case 3:	PORTD = 0b11110010;	break;
		case 4:	PORTD = 0b01100110;	break;
		case 5:	PORTD = 0b10110110;	break;
		case 6:	PORTD = 0b10111110;	break;
		case 7:	PORTD = 0b11100000;	break;
		case 8:	PORTD = 0b11111110;	break;
		case 9:	PORTD = 0b11110110;	break;
		case 10: PORTD = 0b00000010; break;	//символ '-' в центре
		case 11: PORTD = 0b00010000; break;	//символ '-' снизу
		case 12: PORTD = 0b10000000; break;	//символ '-' сверху
	}
}

void ledPrint(unsigned long number, unsigned char cm)	//принимает число и разбивает его на соответсвующие разряды индикатора
{
	clockSubMode = cm;
	if(cm == CLOCKMODE_TIME || cm == CLOCKMODE_DATE)
	{
		secInd2 = number % 10;
		secInd1 = number % 100 / 10;
		minInd2 = number % 1000 / 100;
		minInd1 = number % 10000 / 1000;
		hourInd2 = number % 100000 / 10000;
		hourInd1 = number / 100000;
	}
	else if(cm == CLOCKMODE_DAYOFWEEK)
 	{
		secInd2 = 10;	//выводим символ '-'
		secInd1 = 10;
		minInd2 = number % 10;
		minInd1 = number / 10;
		hourInd2 = 10;
		hourInd1 = 10;
	}
	else if (cm == CLOCKMODE_MODE)
	{
		secInd2 = 11;	
		secInd1 = 12;
		minInd2 = number % 10;
		minInd1 = number / 10;
		hourInd2 = 12;
		hourInd1 = 11;
	}
}

// Динамическая индикация по таймеру
ISR (TIMER1_COMPA_vect)
{
	if (clockSubMode == CLOCKMODE_SLEEP)	n_count = 10;	//если спящий режим
	
	switch(n_count)
	{
		case 0:	//включаем десятки часов, остальные индикаторы тушим
			PORTC &= ~(1<<indicatorCathode0);
			PORTC &= ~(1<<indicatorCathode1);
			PORTC &= ~(1<<indicatorCathode2);
			PORTC |= (1<<indicatorCathode3);
			PORTB &= ~(1<<indicatorCathode4);
			PORTB &= ~(1<<indicatorCathode5);
			if (clockState == CLOCKSTATE_CORR && ((clockCorr == CLOCKCORR_HOUR) || (clockCorr == CLOCKCORR_DATE)) && !(sec%2)) 
				PORTC &= ~(1<<indicatorCathode3);	
			SegmentChar(hourInd1);	//вывод соответсвующей цифры на индикатор
			break;
		case 1:	//включаем единицы часов, остальные индикаторы тушим
			PORTC &= ~(1<<indicatorCathode0);
			PORTC &= ~(1<<indicatorCathode1);
			PORTC |= (1<<indicatorCathode2);
			PORTC &= ~(1<<indicatorCathode3);
			PORTB &= ~(1<<indicatorCathode4);
			PORTB &= ~(1<<indicatorCathode5);
			if (clockState == CLOCKSTATE_CORR && ((clockCorr == CLOCKCORR_HOUR) || (clockCorr == CLOCKCORR_DATE)) && !(sec%2))
				PORTC &= ~(1<<indicatorCathode2);
			SegmentChar(hourInd2);	//вывод соответсвующей цифры на индикатор
			break;
		case 2:	//включаем десятки минут, остальные индикаторы тушим
			PORTC &= ~(1<<indicatorCathode0);
			PORTC |= (1<<indicatorCathode1);
			PORTC &= ~(1<<indicatorCathode2);
			PORTC &= ~(1<<indicatorCathode3);
			PORTB &= ~(1<<indicatorCathode4);
			PORTB &= ~(1<<indicatorCathode5);
			if (clockState == CLOCKSTATE_CORR && ((clockCorr == CLOCKCORR_MIN) || (clockCorr == CLOCKCORR_MONTH) || clockCorr == CLOCKCORR_DAYOFWEEK) && !(sec%2))
				PORTC &= ~(1<<indicatorCathode1);
			SegmentChar(minInd1);	//вывод соответсвующей цифры на индикатор
			break;
		case 3:	//включаем единицы минут, остальные индикаторы тушим
			PORTC |= (1<<indicatorCathode0);
			PORTC &= ~(1<<indicatorCathode1);
			PORTC &= ~(1<<indicatorCathode2);
			PORTC &= ~(1<<indicatorCathode3);
			PORTB &= ~(1<<indicatorCathode4);
			PORTB &= ~(1<<indicatorCathode5);
			if (clockState == CLOCKSTATE_CORR && ((clockCorr == CLOCKCORR_MIN) || (clockCorr == CLOCKCORR_MONTH) || clockCorr == CLOCKCORR_DAYOFWEEK) && !(sec%2))
				PORTC &= ~(1<<indicatorCathode0);
			SegmentChar(minInd2);	//вывод соответсвующей цифры на индикатор
			break;
		case 4:	//включаем десятки секунд, остальные индикаторы тушим
			PORTC &= ~(1<<indicatorCathode0);
			PORTC &= ~(1<<indicatorCathode1);
			PORTC &= ~(1<<indicatorCathode2);
			PORTC &= ~(1<<indicatorCathode3);
			PORTB &= ~(1<<indicatorCathode4);
			PORTB |= (1<<indicatorCathode5);
			if (clockState == CLOCKSTATE_CORR && ((clockCorr == CLOCKCORR_SEC) || (clockCorr == CLOCKCORR_YEAR)) && !(sec%2))
				PORTB &= ~(1<<indicatorCathode5);
			SegmentChar(secInd1);	//вывод соответсвующей цифры на индикатор
			break;
		case 5:	//включаем единицы секунд, остальные индикаторы тушим			
			PORTC &= ~(1<<indicatorCathode0);
			PORTC &= ~(1<<indicatorCathode1);
			PORTC &= ~(1<<indicatorCathode2);
			PORTC &= ~(1<<indicatorCathode3);
			PORTB |= (1<<indicatorCathode4);
			PORTB &= ~(1<<indicatorCathode5);
			if (clockState == CLOCKSTATE_CORR && ((clockCorr == CLOCKCORR_SEC) || (clockCorr == CLOCKCORR_YEAR)) && !(sec%2))
				PORTB &= ~(1<<indicatorCathode4);
			SegmentChar(secInd2);	//вывод соответсвующей цифры на индикатор	
			break;
		case 10:	//если у нас спящий режим, то тушим все индикаторы
			PORTC &= ~(1<<indicatorCathode0);
			PORTC &= ~(1<<indicatorCathode1);
			PORTC &= ~(1<<indicatorCathode2);
			PORTC &= ~(1<<indicatorCathode3);
			PORTB &= ~(1<<indicatorCathode4);
			PORTB &= ~(1<<indicatorCathode5);
			PORTB &= ~(1<<dotH);
			PORTD &= ~(1<<dotL);
			break;
	}
	n_count++;	//инкрементируем счётчик
	if (n_count > 5) n_count = 0;	//когда счётчик превысил значение 5, сбрасываем его
	
	//работа с точками
	if (clockState == CLOCKSTATE_SHOW)
	{
			if(clockSubMode == CLOCKMODE_TIME)	//мигаем точками, если режим отображения времени
			{
		// 		if (!(PINB&0b01000000))
		// 		{
		// 			PORTB |= (1<<dotH);
		// 			PORTD |= (1<<dotL);
		// 		}
				if (!(sec%2))
				{
					PORTB |= (1<<dotH);
					PORTD |= (1<<dotL);
				}
				else
				{
					PORTB &= ~(1<<dotH);
					PORTD &= ~(1<<dotL);
				}
			}
			
			if(clockSubMode == CLOCKMODE_DATE)	PORTD |= (1<<dotL);	//включаем нижние точки, если режим отображения даты
	}
	else if (clockState == CLOCKSTATE_CORR)	
	{
		if (clockCorr == CLOCKCORR_DATE || clockCorr == CLOCKCORR_MONTH || clockCorr == CLOCKCORR_YEAR)
		{
			PORTD |= (1<<dotL);
		}
		else if (clockCorr == CLOCKCORR_HOUR || clockCorr == CLOCKCORR_MIN || clockCorr == CLOCKCORR_SEC)
		{
			PORTB |= (1<<dotH);
			PORTD |= (1<<dotL);
		}
	}		



}
