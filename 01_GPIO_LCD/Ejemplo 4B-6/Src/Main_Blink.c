/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4B-6
* Nombre del ejercicio	: Blink
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Manejo de Subrutinas (Funciones)
* Fecha de entrega		:

* Descripción:
	Desarrollar un programa en lenguaje C que haga parpadear un LED
	conectado al puerto C. Deberá pasar aproximadamente 500[ms]
	encendido y 500[ms] apagado.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- LED en pin B12

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "GPIO_Config.h"
#include "stm32f4xx.h"

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/

/***************** Prototipos de funciones a utilizar ***************/
void delay_ms(uint16_t ms);
void GPIO_WritePin(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin, uint8_t estado);

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOB_Config();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		GPIO_WritePin(GPIOB,GPIO_ODR_OD12,1);
		delay_ms(500);
		GPIO_WritePin(GPIOB,GPIO_ODR_OD12,0);
		delay_ms(500);
	}
}

/************* Desarrollo de los prototipos de funciones ************/
void GPIO_WritePin(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin, uint8_t estado)
{
	if(estado) GPIOx->BSRR = GPIO_Pin;
	else GPIOx->BSRR = GPIO_Pin << 16U;
}

void delay_ms(uint16_t ms){
	uint16_t i,j;
	for(i = 1; i <= ms; i++){
		for(j = 0; j <= 1297; j++){ // 1297 para 16MHz
			__asm("NOP");
		}
	}
	return;
}
/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


