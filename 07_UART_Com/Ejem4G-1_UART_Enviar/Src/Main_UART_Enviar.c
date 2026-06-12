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
	Transmisor (Tx):
	Diseñar un programa en lenguaje C con controladores CMSIS que sea
	capaz de enviar vía UART un contador de 8 bits que se incrementa
	cada 250[ms].

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- USART1 -> Tx <-> PB6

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
uint8_t cont = 0;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	USART1_Inicializar();
	USART1_Tx_Config();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		USART1_EnviarByte(cont);
		delay_ms(250);
		cont++;
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


