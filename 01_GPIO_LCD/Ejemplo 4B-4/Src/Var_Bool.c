/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4B-4
* Nombre del ejercicio	: Variables booleanas
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Manejo de Puertos
* Fecha de entrega		:

* Descripción:
	Desarrolle un programa en lenguaje C que encienda el LED1 con el
	botón BT1 y lo apague con el botón BT2.
	El LED se debe mantener encendido/apagado aunque se deje de pulsar
	el botón correspondiente.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- LED en pin B12
	- BT1 en pin B10 y BT2 en pin B1
====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"

/********************* Constantes de compilador *********************/
#define BT1	((GPIOB->IDR >> GPIO_IDR_ID10_Pos) & 1U)
#define	BT2	((GPIOB->IDR >> GPIO_IDR_ID1_Pos) & 1U)

/******************* Variables globales de proceso ******************/
_Bool BND = 0;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	//Puerto B
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;	//Reloj de GPIOB

	//Entradas
	GPIOB->MODER &= ~(GPIO_MODER_MODER10 | GPIO_MODER_MODER1);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPDR10 | GPIO_PUPDR_PUPDR1);
	GPIOB->PUPDR |= (GPIO_PUPDR_PUPDR10_0 | GPIO_PUPDR_PUPDR1_0);

	//Salidas
	GPIOB->MODER &= ~GPIO_MODER_MODER12;	//Limpia MODER12
	GPIOB->MODER |= GPIO_MODER_MODER12_0;	//B12 como salida

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		if(!BT1) BND = 1;
		else if(!BT2) BND = 0;

		if(BND) GPIOB->ODR |= GPIO_ODR_OD12;
		else GPIOB->ODR &= ~GPIO_ODR_OD12;
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


