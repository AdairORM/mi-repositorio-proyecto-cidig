/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4D-4
* Nombre del ejercicio	: Blink con TIMx
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Manejo de temporizadores (Base de tiempo)
* Fecha de entrega		:

* Descripción:
	Desarrollar un programa en lenguaje C que haga parpadear un LED
	conectado al puerto B. Deberá pasar aproximadamente 500[ms]
	encendido y 500[ms] apagado. Utilice el temporizador TIM11 y su
	respectiva interrupción por desbordamiento.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	-  LED en B12

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"
#include "GPIO_Config.h"
#include "TIMx_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOB_Config();
	TIM11_Config();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){

	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void TIM1_TRG_COM_TIM11_IRQHandler(){
	GPIOB->ODR ^= GPIO_ODR_OD12;
	TIM11->SR &= ~TIM_SR_UIF; // Limpia bandera de interrupción
}
//====================================================================


