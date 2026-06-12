/*
 * Config_Perif.c
 *
 *  Created on: Oct 14, 2025
 *      Author: ignacio
 */

#include "GPIO_Config.h"
#include "stm32f4xx.h"

/************* Desarrollo de los prototipos de funciones ************/
void GPIOA_Config(void){

}

void GPIOB_Config(void){
	//GPIOB
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

	GPIOB->MODER &= ~(GPIO_MODER_MODER1 | GPIO_MODER_MODER12);
	GPIOB->MODER |= GPIO_MODER_MODER12_0;
	GPIOB->BSRR = GPIO_BSRR_BR12;

	GPIOB->PUPDR &= ~GPIO_PUPDR_PUPDR1;
	GPIOB->PUPDR |= GPIO_PUPDR_PUPDR1_0;
}
