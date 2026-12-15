/*
 * ADC_Master.h
 *
 * Created: 11/03/2021 00:21:57
 *  Author: David
 */ 


#ifndef ADC_MASTER_H_
#define ADC_MASTER_H_

#include <avr/io.h>
#include <avr/cpufunc.h>	//Para incluir la funcion _NOP();

//Configuracion inicial
#define LEFT_ADJUST (1<<ADLAR)
#define RIGHT_ADJUST (0<<ADLAR)
#define REFERENCE_AREF 0b00000000	//AREF, Internal Vref turned off
#define REFERENCE_AVCC 0b01000000	//AVCC with external capacitor at AREF pin
#define REFERENCE_INT  0b11000000	//Internal 2.56V Voltage Reference with external capacitor at AREF pin

//Seleccion de canales analogicos y ganancias
//29 Opciones disponibles
enum channelGain{
	//Principales
	ADC0_SINGLE = 0x00,
	ADC1_SINGLE,
	ADC2_SINGLE,
	ADC3_SINGLE,
	ADC4_SINGLE,
	ADC5_SINGLE,
	ADC6_SINGLE,
	ADC7_SINGLE,
	//Extras
	ADC0_ADC0_10X,
	ADC1_ADC0_10X,
	ADC0_ADC0_200X,
	ADC1_ADC0_200X,
	ADC2_ADC2_10X,
	ADC3_ADC2_10X,
	ADC2_ADC2_200X,
	ADC3_ADC2_200X,
	ADC0_ADC1_1X,
	ADC1_ADC1_1X,
	ADC2_ADC1_1X,
	ADC3_ADC1_1X,
	ADC4_ADC1_1X,
	ADC5_ADC1_1X,
	ADC6_ADC1_1X,
	ADC7_ADC1_1X,
	ADC0_ADC2_1X,
	ADC1_ADC2_1X,
	ADC2_ADC2_1X,
	ADC3_ADC2_1X,
	ADC4_ADC2_1X,
	};

void ADC_Init(uint8_t reference, uint8_t leftAdjust);
uint16_t ADC_Read(uint8_t channel);


#endif /* ADC_MASTER_H_ */