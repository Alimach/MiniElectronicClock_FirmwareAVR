#include "usart.h"

void USART_Ini (unsigned int speed)
{
	//регистр UBRR отвечает за установку скорости USART
	UBRRH = (unsigned char) (speed>>8);	//запишем в UBRRH старшую часть от speed
	UBRRL = (unsigned char) (speed);	//запишем в UBRRL младшую часть от speed
	UCSRB = (1<<RXEN)|(1<<TXEN);	//включаем прием и передачу по USART
	UCSRB |= (1<<RXCIE);	//разрешаем прерывание при передаче
	UCSRA |= (1<<U2X);	//включаем удвоение скорости
	UCSRC = (1<<URSEL)|(1<<USBS)|(1<<UCSZ1)|(1<<UCSZ0);
	//обращаемся именно к регистру UCSRC  (URSEL=1),
	//включаем асинхронный режим (UMSEL=0)
	//без контроля четности (UPM0=0, UPM1=0)
	//используем один стоп-бит (USBS=0)
	//8-битная посылка (UCSZ1=1, UCSZ0=1)
}

void USART_Transmit (unsigned char data)	//функция отправки данных
{
	while (!(UCSRA & (1<<UDRE)));	//ожидание опустошения буфера приема
	UDR = data;	//начало передачи данных
}