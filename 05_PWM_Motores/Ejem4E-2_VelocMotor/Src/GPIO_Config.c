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
	RCC->AHB1ENR = RCC_AHB1ENR_GPIOAEN;

    GPIOA->MODER &= ~GPIO_MODER_MODER8;
    GPIOA->MODER |= GPIO_MODER_MODER8_1;
    GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL8;
    GPIOA->AFR[1] |=  GPIO_AFRH_AFSEL8_0;
    GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED8;
}

void GPIOB_Config(void){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

	GPIOB->MODER &= ~GPIO_MODER_MODER1;
	GPIOB->PUPDR &= ~GPIO_PUPDR_PUPDR1;
	GPIOB->PUPDR |= GPIO_PUPDR_PUPDR1_0;
}
