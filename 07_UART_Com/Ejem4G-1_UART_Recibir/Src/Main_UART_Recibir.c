/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4G-1
* Nombre del ejercicio	: Protocolo UART
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Comunicación serial asíncrona
* Fecha de entrega		:

* Descripción:
	Receptor (Rx):
	Diseñar un programa en lenguaje C con controladores CMSIS que sea
	capaz de recibir vía UART el contador de 8 bits generado por el
	transmisor y mostrarlo en binario mediante LEDs. Utilizar la
	interrupción por recepción de datos.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- USART1 -> Rx <-> PB7

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"
#include "GPIO_Config.h"
#include "USART_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/
uint8_t contRX = 0;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	USART1_Inicializar();
	USART1_Rx_Config();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		MostrarByte(contRX);
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void USART1_IRQHandler(void){
	contRX = (uint8_t)USART1->DR; // Leer DR limpia RXNE
}
//====================================================================


