/*
 * EXTI_Config.c
 *
 *  Created on: Oct 16, 2025
 *      Author: ignacio
 */

#include "stm32f4xx.h"
#include "EXTI_Config.h"

/************* Desarrollo de los prototipos de funciones ************/

void EXTI10_Config(void){
	// BT1 en PB10 -> EXTI10
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
	SYSCFG->EXTICR[2] &= ~SYSCFG_EXTICR3_EXTI10;
	SYSCFG->EXTICR[2] |=  SYSCFG_EXTICR3_EXTI10_PB;
	EXTI->IMR  |=  EXTI_IMR_MR10;
	EXTI->RTSR &= ~EXTI_RTSR_TR10;
	EXTI->FTSR |=  EXTI_FTSR_TR10;
	NVIC_EnableIRQ(EXTI15_10_IRQn);
	NVIC_SetPriority(EXTI15_10_IRQn, 1);
}

void EXTI5_Config(void){
	// BT4 en PA5 -> EXTI5
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
	SYSCFG->EXTICR[1] &= ~SYSCFG_EXTICR2_EXTI5;
	SYSCFG->EXTICR[1] |=  SYSCFG_EXTICR2_EXTI5_PA;
	EXTI->IMR  |=  EXTI_IMR_MR5;
	EXTI->RTSR &= ~EXTI_RTSR_TR5;
	EXTI->FTSR |=  EXTI_FTSR_TR5;
	NVIC_EnableIRQ(EXTI9_5_IRQn);
	NVIC_SetPriority(EXTI9_5_IRQn, 1);
}
