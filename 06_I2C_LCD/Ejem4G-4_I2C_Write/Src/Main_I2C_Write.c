/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4G-1
* Nombre del ejercicio	: Escritura I2C
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Comunicación serial síncrona (I2C)
* Fecha de entrega		:

* Descripción:
	Diseñar un programa en lenguaje C que sea capaz de enviar por el
	bus I2C, un contador de 8 bits desde el microcontrolador hacia el
	expansor PCF8574.
	El contador se incrementa cada 250[ms]

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- Módulo I2C1 a 100[kHz]
	- SDA -> PB9
	- SCL -> PB8

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"
#include "GPIO_Config.h"
#include "I2C_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/
#define DIR_PCF8574  0x20   // Dirección del PCF8574 (7-bits) revisar esa dirección que sea siempre correcta

/******************* Variables globales de proceso ******************/
uint8_t cont = 0;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	I2C1_Inicializar_Maestro();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		I2C1_Start();
		I2C1_EnviarDirR_W(DIR_PCF8574,W);
		I2C1_EscribirByte(cont);
		I2C1_Stop();
		delay_ms(250);
		cont++;
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


