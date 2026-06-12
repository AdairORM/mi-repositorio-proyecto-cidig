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
	capaz de enviar vía UART el valor del resultado de una conversión
	ADC con resolución de 12 bits.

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
#include "ADC_Config.h"
#include "USART_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/
uint16_t val_Tx = 0;

/***************** Prototipos de funciones a utilizar ***************/
void USART1_Enviar(uint16_t Dato16);

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOB_Config();
	ADC1_Config();
	USART1_Inicializar();
	USART1_Tx_Config();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		val_Tx = LeerADC(8);
		USART1_Enviar(val_Tx);
		delay_ms(50);
	}
}

/************* Desarrollo de los prototipos de funciones ************/
void USART1_Enviar(uint16_t Dato16){
	uint8_t buf_Tx = 0;
	USART1_EnviarByte('i');
	buf_Tx = Dato16 & 0x00FF;
	USART1_EnviarByte(buf_Tx);
	buf_Tx = (Dato16 & 0xFF00) >> 8;
	USART1_EnviarByte(buf_Tx);
}
/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


