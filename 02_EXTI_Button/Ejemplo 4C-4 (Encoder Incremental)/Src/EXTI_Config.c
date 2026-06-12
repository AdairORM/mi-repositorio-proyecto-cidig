/*
 * EXTI_Config.c
 *
 *  Created on: Oct 16, 2025
 *      Author: ignacio
 */

#include "stm32f4xx.h"
#include "EXTI_Config.h"

/************* Desarrollo de los prototipos de funciones ************/
void EXTIs_Config(void){
	//EXTI en A3, A2
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
	SYSCFG->EXTICR[0] &= ~(SYSCFG_EXTICR1_EXTI3 | SYSCFG_EXTICR1_EXTI1);
	EXTI->IMR  |=  ( EXTI_IMR_MR3 |  EXTI_IMR_MR1);
	EXTI->RTSR &= ~(EXTI_RTSR_TR3 | EXTI_RTSR_TR1);
	EXTI->FTSR &= ~(EXTI_FTSR_TR3 | EXTI_FTSR_TR1);
	EXTI->FTSR |=  (EXTI_FTSR_TR3 | EXTI_FTSR_TR1);
	EXTI->PR   &= ~(  EXTI_PR_PR3 |   EXTI_PR_PR1);

	NVIC_EnableIRQ(EXTI3_IRQn);
	NVIC_EnableIRQ(EXTI1_IRQn);
	NVIC_SetPriority(EXTI3_IRQn,1);
	NVIC_SetPriority(EXTI1_IRQn,1);
}
