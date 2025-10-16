#ifndef TEI_H_
#define TEI_H_

#include "main.h"

void TWI_Init(void);	//Инициализация
void TWI_StartCondition(void);	//Условие START
void TWI_StopCondition(void);	//Условие STOP
void TWI_SendByte(unsigned char c);	//Передача байта
void TWI_SendByteByADDR(unsigned char c,unsigned char addr);	//Передача байта по определённому адресу
unsigned char TWI_ReadByte(void);	//Чтение байта
unsigned char TWI_ReadLastByte(void);	//Чтение последнего байта


#endif 