/*
 * Config_Perif.c
 *
 *  Created on: Oct 14, 2025
 *      Author: ignacio
 */

#include "stm32f4xx.h"
#include "TIMx_Config.h"

/************* Desarrollo de los prototipos de funciones ************/
void TIM1_Config(void){

}

void TIM2_Config(void){

}

void TIM3_Config(void){

}

void TIM4_Config(void){

}

void TIM5_Config(void){

}

void TIM9_Config(void){

}

void TIM10_Config(void){

}

void TIM11_Config(void){ // timer a ocupar
	RCC->APB2ENR |= RCC_APB2ENR_TIM11EN;

	TIM11->PSC = 15999; //16000-1, no hay asignación compueta, es una simple ya que no nos la pide el contador nos transforma el número a binario
	TIM11->ARR = 499; //500-1
	TIM11->CNT = 0;

	TIM11->DIER |= TIM_DIER_UIE;  // este es un registro que necesita la asignación compuesta porque necesita un número
	TIM11->SR &= ~TIM_SR_UIF; //bajamos la bandera
	TIM11->CR1  |= TIM_CR1_CEN; //habilitamos el contador

	NVIC_EnableIRQ(TIM1_TRG_COM_TIM11_IRQn);
	NVIC_SetPriority(TIM1_TRG_COM_TIM11_IRQn, 1);
}
