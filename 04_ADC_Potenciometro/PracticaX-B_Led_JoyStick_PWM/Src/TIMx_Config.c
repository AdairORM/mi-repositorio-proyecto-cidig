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
	RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;

	TIM1->CR1 = 0;
	TIM1->CR2 = 0;

	// PSC = 7  -> f_timer = 16MHz / 8 = 2,000,000 Hz
	// ARR = 999 -> f_PWM  = 2,000,000 / 1000 = 2,000 Hz
	// Resolución: 1000 pasos (0 a 1000)
	TIM1->PSC = 7;
	TIM1->ARR = 1000 - 1;

	// Canal 1 (PA8) en modo PWM1
	TIM1->CCMR1 &= ~(TIM_CCMR1_OC1M | TIM_CCMR1_CC1S);
	TIM1->CCMR1 |=  (6UL << TIM_CCMR1_OC1M_Pos);
	TIM1->CCMR1 |=  TIM_CCMR1_OC1PE;

	// Canal 2 (PA9) en modo PWM1
	TIM1->CCMR1 &= ~(TIM_CCMR1_OC2M | TIM_CCMR1_CC2S);
	TIM1->CCMR1 |=  (6UL << TIM_CCMR1_OC2M_Pos);
	TIM1->CCMR1 |=  TIM_CCMR1_OC2PE;

	// Canal 3 (PA10) en modo PWM1
	TIM1->CCMR2 &= ~(TIM_CCMR2_OC3M | TIM_CCMR2_CC3S);
	TIM1->CCMR2 |=  (6UL << TIM_CCMR2_OC3M_Pos);
	TIM1->CCMR2 |=  TIM_CCMR2_OC3PE;

	// Canal 4 (PA11) en modo PWM1
	TIM1->CCMR2 &= ~(TIM_CCMR2_OC4M | TIM_CCMR2_CC4S);
	TIM1->CCMR2 |=  (6UL << TIM_CCMR2_OC4M_Pos);
	TIM1->CCMR2 |=  TIM_CCMR2_OC4PE;

	// Valores iniciales en 0
	TIM1->CCR1 = 0;
	TIM1->CCR2 = 0;
	TIM1->CCR3 = 0;
	TIM1->CCR4 = 0;

	// Habilitar salidas de los 4 canales
	TIM1->CCER |= (TIM_CCER_CC1E | TIM_CCER_CC2E
				 | TIM_CCER_CC3E | TIM_CCER_CC4E);

	TIM1->CR1  |= TIM_CR1_ARPE;   // Habilitar auto-reload preload
	TIM1->BDTR |= TIM_BDTR_MOE;   // Habilitar salida principal TIM1
	TIM1->CR1  |= TIM_CR1_CEN;    // Iniciar contador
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

void TIM11_Config(void){
	RCC->APB2ENR |= RCC_APB2ENR_TIM11EN;

	// PSC = 16000-1 -> f_timer = 16MHz / 16000 = 1000 Hz (1 ms/tick)
	// ARR = 20-1    -> T_overflow = 20 ms (antes 250 ms)
	// Mejora tiempo de respuesta al joystick y velocidad del fade
	TIM11->PSC = 16000 - 1;
	TIM11->ARR = 20 - 1;
	TIM11->CNT = 0;

	TIM11->DIER |= TIM_DIER_UIE;
	TIM11->SR   &= ~TIM_SR_UIF;
	TIM11->CR1  |= TIM_CR1_CEN;

	NVIC_EnableIRQ(TIM1_TRG_COM_TIM11_IRQn);
	NVIC_SetPriority(TIM1_TRG_COM_TIM11_IRQn, 1);
}
