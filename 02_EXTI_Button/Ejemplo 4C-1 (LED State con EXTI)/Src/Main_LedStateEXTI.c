/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4C-1
* Nombre del ejercicio	: LED State con EXTI
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Manejo de Interrupciones
* Fecha de entrega		:

* Descripción:
	Desarrollar un programa en lenguaje C que controle un LED
	alternando su estado con cada pulsación de un botón.
	Utilizar la interrupción externa.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	-  LED1 -> B12
	-  BT2  -> B1

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"
#include "GPIO_Config.h"
#include "EXTI_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOB_Config();
	EXTI1_Config();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){

	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void EXTI1_IRQHandler(void){
	GPIOB->ODR ^= GPIO_ODR_OD12;
	EXTI->PR |= EXTI_PR_PR1;
}
//====================================================================

