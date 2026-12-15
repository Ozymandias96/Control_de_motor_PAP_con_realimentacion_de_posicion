/*
 * Motor_PAP_con_retroalimentacion.c
 *
 * Created: 16/08/2022 00:10:02
 * Author : david
 */ 

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "USART_Master.h"
#include "ADC_Master.h"

#define MOTOR_EN PORTC0
#define MOTOR_DIR PORTC1
#define MOTOR_STEP PORTC2

#define MIN_POT 150
#define MAX_POT 894
#define OFFSET_POT 10

uint16_t lectura;
volatile uint8_t flagMotor = 0;
volatile int setPoint = 90;

//Declaracion de funciones
void configTimerCTC(void);
void moveMotorPAP(int angle);

int main(void)
{
	DDRC |= (1<<DDC0) | (1<<DDC1) | (1<<DDC2);
	PORTC &= ~(1<<PORTC0) & ~(1<<PORTC1) & ~(1<<PORTC2);
	
	USART_Init(74880);
	USART_PrintTextln("Iniciando proyecto motor PAP con retroalimentacion !");
	ADC_Init(REFERENCE_AVCC, RIGHT_ADJUST);
	
	configTimerCTC();
	while(1)
	{
		int setAngle = 90;
		moveMotorPAP(setAngle);
		_delay_ms(2000);
		for(int i=0; i<=180; i+=1)
		{
			moveMotorPAP(i);
			_delay_ms(100);
		}
		_delay_ms(2000);
		for(int i=180; i>=0; i-=1)
		{
			moveMotorPAP(i);
			_delay_ms(100);
		}
		_delay_ms(2000);
	}
	
	while(0)
	{
		PORTC &= ~(1<<MOTOR_EN);
		PORTC |= (1<<MOTOR_DIR);
		for (int i=0; i<100; i++)
		{
			PORTC |= (1<<MOTOR_STEP);
			_delay_us(1500);
			PORTC &= ~(1<<MOTOR_STEP);
			_delay_us(1500);
		}
		PORTC |= (1<<MOTOR_EN);
		_delay_ms(1000);
		PORTC &= ~(1<<MOTOR_EN);
		PORTC &= ~(1<<MOTOR_DIR);
		for (int i=0; i<100; i++)
		{
			PORTC |= (1<<MOTOR_STEP);
			_delay_us(15000);
			PORTC &= ~(1<<MOTOR_STEP);
			_delay_us(15000);
		}
		PORTC |= (1<<MOTOR_EN);
		_delay_ms(1000);
	}
	
	while (0)
	{
		lectura = ADC_Read(ADC0_SINGLE);
		USART_PrintText("Lectura de ADC0: ");
		USART_PrintNumberln((unsigned long)lectura, 10);
		_delay_ms(500);
	}
}

void configTimerCTC(void)
{
	cli();
	// Timer0 en modo CTC, prescaler de 1 y cambio de estado de pin OC0
	TCCR0 = (1 << WGM01) | (1 << CS01) | (1 << CS00);
	// Registro OCR0 para 2800us (357Hz)
	OCR0 = 218;
	//Habilita interrupcion por CTC
	TIMSK = (1 << OCIE0);
	sei();
}

void moveMotorPAP(int angle)
{
	setPoint = (((MAX_POT-MIN_POT)/180)*angle) + MIN_POT;
	
	//USART_PrintText("Setpoint: ");
	//USART_PrintNumber((unsigned long)setPoint, 10);
	//USART_PrintText("\t Lectura de ADC 0: ");
	//USART_PrintNumberln((unsigned long)pot, 10);
}

ISR(TIMER0_COMP_vect)
{
	int pot = ADC_Read(ADC0_SINGLE);
	if ((pot <= setPoint + OFFSET_POT) && (pot >= setPoint - OFFSET_POT))
	{
		PORTC |= (1<<MOTOR_EN);
		flagMotor = 0;
		USART_PrintTextln("C");
		return;
	}
	
	if (pot > (setPoint - OFFSET_POT))
	{
		PORTC &= ~(1<<MOTOR_EN);
		PORTC &= ~(1<<MOTOR_DIR);
		flagMotor = 1;
		USART_PrintTextln("L");
	}else if (pot < (setPoint + OFFSET_POT))
	{
		PORTC &= ~(1<<MOTOR_EN);
		PORTC |= (1<<MOTOR_DIR);
		flagMotor = 1;
		USART_PrintTextln("R");
	}
	
	if (flagMotor)
	{
		PORTC ^= (1<<MOTOR_STEP); //Toggle bit
	}
}