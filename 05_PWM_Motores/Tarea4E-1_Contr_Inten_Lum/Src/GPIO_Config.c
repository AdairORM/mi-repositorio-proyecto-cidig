/*
 * Config_Perif.c
 *
 *  Created on: Oct 14, 2025
 *      Author: ignacio
 */

#include "stm32f4xx.h"
#include "GPIO_Config.h"

/************* Desarrollo de los prototipos de funciones ************/
void GPIOA_Config(void){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

	// PA8 como salida de función alternativa (TIM1_CH1, AF1)
	GPIOA->MODER  &= ~GPIO_MODER_MODER8;
	GPIOA->MODER  |=  GPIO_MODER_MODER8_1;
	GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL8;
	GPIOA->AFR[1] |=  GPIO_AFRH_AFSEL8_0;
	GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED8;

	// PA5 como entrada (BT4)
	GPIOA->MODER  &= ~GPIO_MODER_MODER5;
	GPIOA->PUPDR  &= ~GPIO_PUPDR_PUPD5;
	GPIOA->PUPDR  |=  GPIO_PUPDR_PUPD5_0;
}

void GPIOB_Config(void){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

	// PB10 como entrada (BT1)
	GPIOB->MODER  &= ~GPIO_MODER_MODER10;
	GPIOB->PUPDR  &= ~GPIO_PUPDR_PUPD10;
	GPIOB->PUPDR  |=  GPIO_PUPDR_PUPD10_0;
}
