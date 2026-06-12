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
#include "ADC_Config.h"
#include "I2C_Config.h"
#include "Funciones.h"
#include "LCD_I2C_4bits.h"
#include "stdio.h"

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/
uint16_t val_ADC = 0;
char bufLCD[20];

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOB_Config();
	ADC1_Config();
	I2C1_Inicializar_Maestro();
    delay_ms(1);
    LCD_Inicializar();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		val_ADC = LeerADC(8);

		LCD_PonerCursorRC(0,0);
		LCD_EnviarCadena("    Ejemplo 4G-7    ");

		LCD_PonerCursorRC(1,0);
		LCD_EnviarCadena("I2C Envio Multi-Byte");

		LCD_PonerCursorRC(2,0);
		LCD_EnviarCadena("  LCD con PCF8574   ");

		sprintf(bufLCD,"Valor ADC: %4d",val_ADC);
		LCD_PonerCursorRC(3,2);
		LCD_EnviarCadena(bufLCD);
		delay_ms(50);
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


