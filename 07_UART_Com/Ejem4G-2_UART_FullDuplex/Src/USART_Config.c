/*
 * Config_Perif.c
 *
 *  Created on: Oct 14, 2025
 *      Author: ignacio
 */

#include "stm32f4xx.h"
#include "USART_Config.h"

/************* Desarrollo de los prototipos de funciones ************/
void USART1_Inicializar(void){
	//Tx -> PB6 y Rx -> PB7
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    GPIOB->MODER &= ~(GPIO_MODER_MODE7 | GPIO_MODER_MODE6);
    GPIOB->MODER |=  (GPIO_MODER_MODE7_1 | GPIO_MODER_MODE6_1);
    GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL7 | GPIO_AFRL_AFSEL6);
    GPIOB->AFR[0] |= (7 << GPIO_AFRL_AFSEL7_Pos);
    GPIOB->AFR[0] |= (7 << GPIO_AFRL_AFSEL6_Pos);

	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

	USART1->CR1 |= USART_CR1_UE;  	//Habilitar USART
	USART1->CR1 &= ~USART_CR1_M;	//8 BITS
	USART1->CR2 &= ~USART_CR2_STOP;	//1 bit de stop
	USART1->BRR = 0x0683;			//9600 baudios
}

void USART1_Tx_Config(void){
	USART1->CR1 |= USART_CR1_TE;  	//Habilitar Tx
}

void USART1_Rx_Config(void){
    USART1->CR1 |= USART_CR1_RE;  		//Habilitar Rx
    USART1->CR1 |= USART_CR1_RXNEIE; 	//Habilitar interrupción por dato recibido

    NVIC_EnableIRQ(USART1_IRQn);
    NVIC_SetPriority(USART1_IRQn, 1);
}

void USART1_EnviarByte(uint8_t dato){
    while (!(USART1->SR & USART_SR_TXE));  // esperar buffer vacío
    USART1->DR = dato;                     // enviar byte
}
