#include "button.h"

#define BUTTONPORT PORTB

//кнопки на портах PB0...PB3
#define BUTTON_PIN PINB
#define BUTTON_PLUS_PIN PINB0	//кнопка "Плюс"
#define BUTTON_MINUS_PIN PINB1	//кнопка "Минус"
#define BUTTON_CORR_PIN	PINB2	//кнопка "Корректировка"
#define BUTTON_MODE_PIN PINB3	//кнопка "Режим"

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

#define BUTTON_INC 201	//инкрементируем счётчик кнопки
#define BUTTON_NOINC 202	//не инкрементируем счётчик кнопки

//направления изменения значения в часах (увеличивать или уменьшать)
#define DIRECTIONPLUS 0
#define DIRECTIONMINUS 1


extern unsigned char clockState;	//состояние часов

extern unsigned int buttonModeCnt;	//счётчик нажатия кнопки Mode
extern unsigned char buttonModeInc;
unsigned char buttonModeStatus = 0;	//статус кнопки Mode (былали она нажата)
unsigned char buttonModeDelay;	//Задержка кнопки Mode

extern unsigned int buttonCorrCnt;	//счётчик нажатия кнопки Corr
extern unsigned char buttonCorrInc;
unsigned char buttonCorrStatus = 0;	//статус кнопки Corr (былали она нажата)
unsigned char buttonCorrDelay;	//Задержка кнопки Corr

extern unsigned int buttonPlusCnt;	//счетчик нажатия кнопки Plus
extern unsigned char buttonPlusInc;
unsigned char buttonPlusStatus = 0;
unsigned char buttonPlusDelay;

extern unsigned char clockGeneralMode;	//общий режим отображения

extern unsigned char clockCorr;	//режим корректировки

//обработка нажатия кнопок
ISR(TIMER0_OVF_vect)
{
	//MODE
	//-----------------------------
	if (buttonModeStatus == 1)	buttonModeDelay++;	//если кнопка Mode была нажата, ждем 30 циклов таймера0
	if (buttonModeDelay > 30)	//когда прошло 30 циклов (около 1 секунды)
	{
		buttonModeStatus = 0;	//сбрасываем статус кнопки mode
		buttonModeDelay = 0;	//сбрасываем задержку кнопки Mode
	}	
	//--------------------------------
	
	//CORR
	//-----------------------------
	if (buttonCorrStatus == 1)	buttonCorrDelay++;	//если кнопка Mode была нажата, ждем 30 циклов таймера0
	if (buttonCorrDelay > 30)	//когда прошло 30 циклов (около 1 секунды)
	{
		buttonCorrStatus = 0;	//сбрасываем статус кнопки mode
		buttonCorrDelay = 0;	//сбрасываем задержку кнопки Mode
	}
	//--------------------------------
	
	//PLUS
	//-----------------------------
	if (buttonPlusStatus == 1)	buttonPlusDelay++;	//если кнопка Mode была нажата, ждем 30 циклов таймера0
	if (buttonPlusDelay > 30)	//когда прошло 30 циклов (около 1 секунды)
	{
		buttonPlusStatus = 0;	//сбрасываем статус кнопки mode
		buttonPlusDelay = 0;	//сбрасываем задержку кнопки Mode
	}
	//--------------------------------
	
	//обработка состояний часов по кнопкам
	if (clockState == CLOCKSTATE_SHOW)	//если состояние SHOW
	{
		//MODE
		//по короткому нажатию кнопки Mode в состоянии SHOW переключаем режимы по циклу от CLOCKMODE_COMBINED_ALL до CLOCKMODE_DAYOFWEEK
		//по длинному нажатию кнопки Mode включаем режим SLEEP 
		if ((!(BUTTON_PIN&(1<<BUTTON_MODE_PIN))) && (buttonModeStatus == 0))	//если кнопка нажата и это не продолжение нажатия
		{
			buttonModeCnt++;	//инкрементируем счётчик кнопки
		}
		else //иначе если короткое нажатие
		{
			if ((buttonModeCnt > 3) && (buttonModeCnt <= 60))	//обработка короткого нажатия (если до 3, то это дребезг)
			{
				if(clockGeneralMode < 4) clockGeneralMode++;	//если режим часов не SLEEP, включим следующий режим
				else clockGeneralMode = 0;	//если дошли до режима SLEEP, переходим снова в начальный режим		
				buttonModeInc = BUTTON_INC;	//включим прибавление
			}
			buttonModeCnt = 0;	//сбросим счетчик
		}
		if (buttonModeCnt > 60) //обработка длинного нажатия
		{
			clockGeneralMode = CLOCKMODE_SLEEP;
			buttonModeInc = BUTTON_NOINC;	//выключим прибавление
			buttonModeCnt = 0;
			buttonModeStatus = 1;
		}
		
		//CORR
		//по короткому нажатию кнопки Corr в режиме SHOW переходим в режим настройки часов
		if ((!(BUTTON_PIN&(1<<BUTTON_CORR_PIN))) && (buttonCorrStatus == 0))	//если кнопка Corr нажата и это не продолжение нажатия
		{
			buttonCorrCnt++;	//инкрементируем счётчик кнопки
		}
		else //иначе если короткое нажатие
		{
			if ((buttonCorrCnt > 3) && (buttonCorrCnt <= 60))	//обработка короткого нажатия (если до 3, то это дребезг)
			{
				clockState = CLOCKSTATE_CORR;
				buttonCorrInc = BUTTON_INC;	//включим прибавление
			}
			buttonCorrCnt = 0;	//сбросим счетчик
		}
		if (buttonCorrCnt > 60) //обработка длинного нажатия
		{
			buttonCorrInc = BUTTON_NOINC;	//выключим прибавление
			buttonCorrCnt = 0;
			buttonCorrStatus = 1;
		}
	}
	
	//////////////////////////////////////
	else if (clockState == CLOCKSTATE_CORR)	//если состояние CORR
	{
		//CORR
		//по короткому нажатию кнопки Corr в режиме CORR переходим обратно в режим отображения часов
		if ((!(BUTTON_PIN&(1<<BUTTON_CORR_PIN))) && (buttonCorrStatus == 0))	//если кнопка Corr нажата и это не продолжение нажатия
		{
			buttonCorrCnt++;	//инкрементируем счётчик кнопки
		}
		else //иначе если короткое нажатие
		{
			if ((buttonCorrCnt > 3) && (buttonCorrCnt <= 60))	//обработка короткого нажатия (если до 3, то это дребезг)
			{
				clockState = CLOCKSTATE_SHOW;
				buttonCorrInc = BUTTON_INC;	//включим прибавление
			}
			buttonCorrCnt = 0;	//сбросим счетчик
		}
		if (buttonCorrCnt > 60) //обработка длинного нажатия
		{
			buttonCorrInc = BUTTON_NOINC;	//выключим прибавление
			buttonCorrCnt = 0;
			buttonCorrStatus = 1;
		}
		
		//MODE
		if ((!(BUTTON_PIN&(1<<BUTTON_MODE_PIN))) && (buttonModeStatus == 0))	//если кнопка нажата и это не продолжение нажатия
		{
			buttonModeCnt++;	//инкрементируем счётчик кнопки
		}
		else //иначе если короткое нажатие
		{
			if ((buttonModeCnt > 3) && (buttonModeCnt <= 60))	//обработка короткого нажатия (если до 3, то это дребезг)
			{
				if (clockCorr < 6)	clockCorr++;
				else clockCorr = 0;
				buttonModeInc = BUTTON_INC;	//включим прибавление
			}
			buttonModeCnt = 0;	//сбросим счетчик
		}
		if (buttonModeCnt > 60) //обработка длинного нажатия
		{
			buttonModeInc = BUTTON_NOINC;	//выключим прибавление
			buttonModeCnt = 0;
			buttonModeStatus = 1;
		}
		
		//PLUS
		if ((!(BUTTON_PIN&(1<<BUTTON_PLUS_PIN))) && (buttonPlusStatus == 0))	//если кнопка нажата и это не продолжение нажатия
		{
			buttonPlusCnt++;	//инкрементируем счётчик кнопки
		}
		else //иначе если короткое нажатие
		{
			if ((buttonPlusCnt > 3) && (buttonPlusCnt <= 60))	//обработка короткого нажатия (если до 3, то это дребезг)
			{
				buttonPlusInc = BUTTON_INC;	//включим прибавление
			}
			buttonPlusCnt = 0;	//сбросим счетчик
		}
		if (buttonPlusCnt > 60) //обработка длинного нажатия
		{
			buttonPlusInc = BUTTON_NOINC;	//выключим прибавление
			buttonPlusCnt = 0;
			buttonPlusStatus = 1;
		}

	}
}