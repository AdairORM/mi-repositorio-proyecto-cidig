/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4G-3
* Nombre del ejercicio	: Lectura I2C
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Comunicación serial síncrona (I2C)
* Fecha de entrega		:

* Descripción:
	Diseñar un programa en lenguaje C que sea capaz de leer por el bus
	I2C, el estado de los interruptores conectados a los pines del
	expansor PCF8574.
	En el microcontrolador se apreciará el estado de los interruptores
	por medio de LEDs.
	Adicionalmente, se hará uso del pin INT del PCF8574 para leer el
	dato solo cuando ocurra un cambio de estado en los interruptores.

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
#include "EXTI_Config.h"
#include "I2C_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/
#define DIR_PCF8574  0x20   // Dirección del PCF8574 (7-bits)

/******************* Variables globales de proceso ******************/
uint8_t dato = 0, BND = 1;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	EXTI1_Config();
	I2C1_Inicializar_Maestro();
    delay_ms(1);

    //Liberar pines del PCF8574
    I2C1_Start();
    I2C1_EnviarDirR_W(DIR_PCF8574,W);
    I2C1_EscribirByte(0xFF);
    I2C1_Stop();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		if(BND){
			I2C1_Start();
			I2C1_EnviarDirR_W(DIR_PCF8574,R);
			dato = I2C1_LeerByte_NACK();
			I2C1_Stop();

			MostrarByte(dato);
			BND = 0;
		}
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void EXTI1_IRQHandler(void){
	BND = 1;
	EXTI->PR |= EXTI_PR_PR1;
}
//====================================================================


