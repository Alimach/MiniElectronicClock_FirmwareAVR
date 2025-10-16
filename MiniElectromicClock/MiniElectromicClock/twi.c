#include "twi.h"

void TWI_Init(void)
{
	TWBR = 0x20;	//скорость передачи (при 8МГц тактирования МК = 100кГц)
}
 
void TWI_StartCondition(void)
{
	TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
	//разрешаем прерывание (TWINT=1)
	//устанавливаем бит старта (TWSTA=1)
	//запускаем шину (TWEN=1)
	while(!(TWCR & (1<<TWINT)));	//ждём пока установится в 0 TWINT
}

void TWI_StopCondition(void)
{
	TWCR = (1<<TWINT)|(1<<TWSTO)|(1<<TWEN);
	//разрешаем прерывание (TWINT=1)
	//устанавливаем бит стоп (TWSTO=1)
	//запускаем шину (TWEN=1)
}

void TWI_SendByte(unsigned char c)
{
	TWDR = c;	//Запишем байт в регистр данных
	TWCR = (1<<TWINT)|(1<<TWEN);	//включим предачу байта
	while(!(TWCR & (1<<TWINT)));	//ждём пока установится в 0 TWINT
}

void TWI_SendByteByADDR(unsigned char data, unsigned char addr)
{
	TWI_StartCondition(); // Отправим условие START
	TWI_SendByte(addr); // Отправим в шину адрес устройства + бит чтения-записи
	TWI_SendByte(data);// Отправим байт данных
	TWI_StopCondition();// Отправим условие STOP
}

unsigned char TWI_ReadByte(void)
{
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);
	while (!(TWCR & (1<<TWINT)));//ожидание установки бита TWIN
	return TWDR;//читаем регистр данных
}

unsigned char TWI_ReadLastByte(void)
{
	TWCR = (1<<TWINT)|(1<<TWEN);
	while (!(TWCR & (1<<TWINT)));//ожидание установки бита TWIN
	return TWDR;//читаем регистр данных
}