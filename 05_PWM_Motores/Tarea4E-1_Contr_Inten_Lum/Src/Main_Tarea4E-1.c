/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejercicio 4E-4
* Nombre del ejercicio	: Control de Intensidad de LED
* Autor(es)				: Cordova Gutierrez Osvaldo
* 						  Rios Méndez Adair Oswaldo
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Modulación por ancho de pulso (PWM)
* Fecha de entrega		:

* Descripción:
	Desarrollar un programa en lenguaje C con controladores CMSIS que
	sea capaz de controlar la intensidad luminosa de un LED por medio
	de dos botones pulsadores. Se tendrán once niveles de intensidad
	(Nivel 0 = apagado, Nivel 10 = 100% de intensidad).
	El pulsador BT1 (PB10) incrementa la intensidad y BT4 (PA5) la
	decrementa, usando EXTI para ambos botones.
	La señal PWM tiene una frecuencia de 1[kHz] con resolución de 1000
	pasos, considerando fCLK = 16[MHz].
	PSC = 15, ARR = 999 -> fPWM = 16e6/(16*1000) = 1000[Hz]

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- LED1 en PA8  (TIM1_Canal 1, Función alternativa 1)
	- BT1  en PB10 (EXTI10, incrementa nivel)
	- BT4  en PA5  (EXTI5,  decrementa nivel)

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"
#include "GPIO_Config.h"
#include "EXTI_Config.h"
#include "TIMx_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/
#define NIVmax	10

/******************* Variables globales de proceso ******************/
// Arreglo lineal: niveles de 0% a 100% (CCR sobre 1000)
//uint16_t intensidad[NIVmax + 1] = {0, 100, 200, 300, 400, 500,
   //                                600, 700, 800, 900, 1000};

// Arreglo gamma (gamma = 2.2): corrección  para LEDs

uint16_t intensidad[NIVmax + 1] = {0, 7, 37, 97, 189, 316,
                               472, 657, 871, 1000, 1000};

uint8_t nivel = 0;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	EXTI10_Config();
	EXTI5_Config();
	TIM1_Config();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){

	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void EXTI15_10_IRQHandler(void){
	// BT1 en PB10 -> incrementa nivel
	if(nivel < NIVmax){
		nivel++;
	}
	TIM1->CCR1 = intensidad[nivel];
	EXTI->PR |= EXTI_PR_PR10;
}

void EXTI9_5_IRQHandler(void){
	// BT4 en PA5 -> decrementa nivel
	if(nivel > 0){
		nivel--;
	}
	TIM1->CCR1 = intensidad[nivel];
	EXTI->PR |= EXTI_PR_PR5;
}

//====================================================================
