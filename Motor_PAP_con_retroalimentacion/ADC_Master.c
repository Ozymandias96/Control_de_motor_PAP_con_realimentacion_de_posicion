/*
 * ADC_Master.c
 *
 * Created: 11/03/2021 00:22:13
 *  Author: David
 */ 

#include "ADC_Master.h"

void ADC_Init(uint8_t reference, uint8_t leftAdjust){
	//Voltaje de referencia es AVCC;
	//Ajuste a la derecha;
	//ADMUX |= (1<<REFS0);
	ADMUX |= reference | leftAdjust;
	
	//Se habilita el ADC, Se inicia la conversion;
	//Se habilita el disparo automatico del ADC usando el SFIOR,
	//este se configura en modo "free running";
	//Se ajusta el preescaler en 64: 10MHZ/64 = 156 kHz
	//Debe estar entre 50kHz - 200kHz (se recomienda mayor de 100kHz);
	ADCSRA |= (1<<ADEN) | (1<<ADSC) | (1<<ADATE) | (1<<ADPS2) | (1<<ADPS1);
}

uint16_t ADC_Read(uint8_t channel){
	//Se selecciona el canal
	ADMUX |= channel;
	_NOP();
	// Se inicia la conversión.
	ADCSRA |= (1 << ADSC);
	// Espera a que termina la conversión.
	while((ADCSRA&(1<<ADIF))==0);
	return ADC;
}
