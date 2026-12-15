/*
 * USART_Master.h
 *
 * Created: 4/03/2021 11:02:57
 *  Author: Usuario
 */ 


#ifndef USART_MASTER_H_
#define USART_MASTER_H_

#include <avr/io.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void USART_Init(uint32_t ubrr);
void USART_Transmit( unsigned char data );
void USART_PrintText(const char *buffer);
void USART_PrintTextln(const char *buffer);
void USART_PrintNumberln(unsigned long n, int base);
void USART_PrintNumber(unsigned long n, int base);
void USART_PrintNum(unsigned long n, uint8_t base);


#endif /* USART_MASTER_H_ */