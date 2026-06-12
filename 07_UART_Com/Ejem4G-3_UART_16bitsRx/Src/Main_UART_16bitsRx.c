/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4G-3
* Nombre del ejercicio	: UART 16 bits
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Comunicación serial asíncrona
* Fecha de entrega		:

* Descripción:
	Diseñar un programa en lenguaje C con controladores CMSIS que sea
	capaz de recibir vía UART el valor de 16 bits enviado por el
	transmisor y mostrarlo mediante una LCD. Utilizar la interrupción
	por recepción de datos.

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
#include "LCD_4bits.h"
#include "stdio.h"

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/
uint16_t val_Rx = 0, buf_Rx = 0;
uint8_t BN = 1, ind = 0;
char bufLCD[20];

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	USART1_Inicializar();
	USART1_Rx_Config();
	LCD_Inicializar();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		if(BN){
			BN = 0;
	        LCD_PonerCursorRC(0,0);
	        LCD_EnviarCadena("UART+Conversion A-D");

	        sprintf(bufLCD,"Valor: %4d",val_Rx);
	        LCD_PonerCursorRC(1,1);
	        LCD_EnviarCadena(bufLCD);
		}
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void USART1_IRQHandler(void){
	buf_Rx = USART1->DR; // Leer DR limpia RXNE
	switch(ind){
		case 0:
			if(buf_Rx == 'i'){
				ind = 1;
				BN = 0;
			}
			break;
		case 1:
			val_Rx = buf_Rx;
			ind = 2;
			BN = 0;
			break;
		case 2:
			val_Rx |= (buf_Rx << 8);
			ind = 0;
			BN = 1;
			break;
	}
}
//====================================================================


