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

	// Configura PA8, PA9, PA10, PA11 como función alternativa (TIM1 PWM)
	GPIOA->MODER &= ~(GPIO_MODER_MODER11 | GPIO_MODER_MODER10
					| GPIO_MODER_MODER9  | GPIO_MODER_MODER8);
	GPIOA->MODER |=  (GPIO_MODER_MODER11_1 | GPIO_MODER_MODER10_1
					| GPIO_MODER_MODER9_1  | GPIO_MODER_MODER8_1);

	// AF1 = TIM1 para PA8, PA9, PA10, PA11
	GPIOA->AFR[1] &= ~(GPIO_AFRH_AFSEL11 | GPIO_AFRH_AFSEL10
					 | GPIO_AFRH_AFSEL9  | GPIO_AFRH_AFSEL8);
	GPIOA->AFR[1] |=  (GPIO_AFRH_AFSEL11_0 | GPIO_AFRH_AFSEL10_0
					 | GPIO_AFRH_AFSEL9_0  | GPIO_AFRH_AFSEL8_0);

	GPIOA->OSPEEDR |= (GPIO_OSPEEDR_OSPEED11 | GPIO_OSPEEDR_OSPEED10
					 | GPIO_OSPEEDR_OSPEED9  | GPIO_OSPEEDR_OSPEED8);

	// Configura PA6 como modo analógico (VRy del JoyStick)
	GPIOA->MODER &= ~GPIO_MODER_MODER6;
	GPIOA->MODER |=  GPIO_MODER_MODER6;  // 11: modo analógico
	GPIOA->PUPDR &= ~GPIO_PUPDR_PUPDR6;  // Sin resistencias pull-up/down
}

void GPIOB_Config(void){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

	// Configura PB0 como modo analógico (VRx del JoyStick)
	GPIOB->MODER &= ~GPIO_MODER_MODER0;
	GPIOB->MODER |=  GPIO_MODER_MODER0;  // 11: modo analógico
	GPIOB->PUPDR &= ~GPIO_PUPDR_PUPDR0;  // Sin resistencias pull-up/down
}
