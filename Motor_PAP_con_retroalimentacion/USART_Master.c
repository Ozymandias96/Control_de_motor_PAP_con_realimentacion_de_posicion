/*
 * USART_Master.c
 *
 * Created: 4/03/2021 11:03:19
 *  Author: Usuario
 */ 
#include "USART_Master.h"


void USART_Init(uint32_t baud)
{
	uint16_t ubrr = (uint16_t)((uint32_t)F_CPU / (8 * baud)) -1;
	/*Set baud rate */
	UBRRH = (unsigned char)(ubrr>>8);
	UBRRL = (unsigned char)ubrr;
	UCSRA = (1<<U2X);
	/*Enable receiver and transmitter */
	UCSRB = (1<<RXEN)|(1<<TXEN);
	/* Set frame format: 8data, 1stop bit */
	UCSRC = (1<<URSEL)|(3<<UCSZ0);
}
void USART_Transmit( unsigned char data )
{
	/* Wait for empty transmit buffer */
	while ( !( UCSRA & (1<<UDRE)) );
	/* Put data into buffer, sends the data */
	UDR = data;
}
void USART_PrintText(const char *buffer)
{
	while (*buffer!='\0') {
		USART_Transmit(*buffer++);
	}
}

void USART_PrintTextln(const char *buffer)
{
	while (*buffer!='\0') {
		USART_Transmit(*buffer++);
	}
	USART_Transmit('\r');
	USART_Transmit('\n');
}

void USART_PrintNumberln(unsigned long n, int base){
	USART_PrintNumber(n, base);
	USART_Transmit('\r');
	USART_Transmit('\n');
}

void USART_PrintNumber(unsigned long n, int base)
{
	if (base == 0){
		USART_Transmit(n);
	}
	else{
		USART_PrintNum(n, base);
	}
}

void USART_PrintNum(unsigned long n, uint8_t base)
{
	char buf[8 * sizeof(long) + 1]; // Assumes 8-bit chars plus zero byte.
	char *str = &buf[sizeof(buf) - 1];

	*str = '\0';

	// prevent crash if called with base == 1
	if (base < 2) base = 10;

	do {
		char c = n % base;
		n /= base;

		*--str = c < 10 ? c + '0' : c + 'A' - 10;

	} while(n);
	
	while (*str!='\0') {
		USART_Transmit(*str);
		str++;
	}
}