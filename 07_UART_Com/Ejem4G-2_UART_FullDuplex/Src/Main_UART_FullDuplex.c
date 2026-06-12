/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4G-2
* Nombre del ejercicio	: UART Full Dúplex
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Comunicación serial asíncrona
* Fecha de entrega		:

* Descripción:
	Diseñar dos programas en lenguaje C con controladores CMSIS
	(uno para cada µC) que encienda los LEDs conectados a los puertos
	de un STM32F411CEU6 (µC1) de acuerdo con las entradas activas en
	los puertos de otro STM32F411CEU6 (µC2). Además, los LEDs
	conectados a los puertos del µC2, deberán encender de acuerdo con
	las entradas activas del µC1.
	En pocas palabras, se debe realizar una replica doble de puertos.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- USART1 -> Tx <-> PB6
			 ->	Rx <-> PB7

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
#define SW1 GPIOA,GPIO_IDR_ID0
#define SW2 GPIOA,GPIO_IDR_ID1
#define SW3 GPIOA,GPIO_IDR_ID2
#define SW4 GPIOA,GPIO_IDR_ID3
#define BT4 GPIOA,GPIO_IDR_ID5
#define BT3 GPIOA,GPIO_IDR_ID7
#define BT2 GPIOB,GPIO_IDR_ID1
#define BT1 GPIOB,GPIO_IDR_ID10

/******************* Variables globales de proceso ******************/
uint8_t var_Tx = 0, var_Rx = 0;
uint8_t n7 = 0, n6 = 0, n5 = 0, n4 = 0, n3 = 0, n2 = 0, n1 = 0, n0 = 0;

/***************** Prototipos de funciones a utilizar ***************/
uint8_t ToUint8(void);

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	USART1_Inicializar();
	USART1_Tx_Config(); //transmisor
	USART1_Rx_Config(); // receptor

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		var_Tx = ToUint8();
		USART1_EnviarByte(~var_Tx);
		delay_ms(50);
	}
}

/************* Desarrollo de los prototipos de funciones ************/
uint8_t ToUint8(void){
	n7 = GPIO_ReadPin(SW1);
	n6 = GPIO_ReadPin(SW2);
	n5 = GPIO_ReadPin(SW3);
	n4 = GPIO_ReadPin(SW4);
	n3 = GPIO_ReadPin(BT4);
	n2 = GPIO_ReadPin(BT3);
	n1 = GPIO_ReadPin(BT2);
	n0 = GPIO_ReadPin(BT1);
	return (n7 << 7) | (n6 << 6) | (n5 << 5) | (n4 << 4) |
		   (n3 << 3) | (n2 << 2) | (n1 << 1) | (n0 << 0);
}
/************* Desarrollo de las rutinas de interrupción ************/
void USART1_IRQHandler(void){
	var_Rx = (uint8_t)USART1->DR; // Leer DR limpia RXNE
	MostrarByte(var_Rx);
}
//====================================================================


