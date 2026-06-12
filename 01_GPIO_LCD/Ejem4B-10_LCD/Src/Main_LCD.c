/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4B-10
* Nombre del ejercicio	: Display LCD
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Manejo de Subrutinas (Funciones)
* Fecha de entrega		:

* Descripción:
	Desarrollar un programa en lenguaje C que muestre un mensaje en un
	display LCD 20x4 que utilice todos los renglones y columnas
	disponibles. Las entradas de control y datos se conectan de acuerdo
	con el esquema.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- Pines LCD -> [RS E D7 D6 D5 D4] -> [A9 A8 B15 B14 B13 B12]

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h" // micro
#include "GPIO_Config.h" //puertos
#include "Funciones.h" //las funciones
#include "LCD_4bits.h" //para el LCD

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	LCD_Inicializar();
	LCD_PonerCursorRC(0,0);
	LCD_EnviarCadena("Hola mundo total 123");
	LCD_PonerCursorRC(1,0);
	LCD_EnviarCadena("Hola mundo total 456");
	LCD_PonerCursorRC(2,0);
	LCD_EnviarCadena("Hola mundo total 789");
	LCD_PonerCursorRC(3,0);
	LCD_EnviarCadena("Hola mundo total 123");

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){

	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================

