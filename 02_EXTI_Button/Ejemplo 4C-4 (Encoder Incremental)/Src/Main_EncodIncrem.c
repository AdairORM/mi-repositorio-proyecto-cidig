/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4C-4
* Nombre del ejercicio	: Encoder Incrememntal
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Manejo de Interrupciones
* Fecha de entrega		:

* Descripción:
	Desarrolle un programa en lenguaje C que incremente o decremente
	en 1 un contador de 0 a 255 dependiendo del sentido de giro de un
	encoder de cuadratura. El valor del contador se deberá mostrar en
	formato decimal mediante un display LCD 20x4.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- Encoder -> 	   [chA chB SW] -> [A3 A2 A1]
	- LCD 	  -> [RS E D7 D6 D5 D4] -> [A9 A8 B15 B14 B13 B12]

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"
#include "GPIO_Config.h"
#include "EXTI_Config.h"
#include "Funciones.h"
#include "LCD_4bits.h"
#include "stdio.h"

/********************* Constantes de compilador *********************/
#define	chA	 GPIOA,GPIO_IDR_ID3
#define	chB	 GPIOA,GPIO_IDR_ID2

/******************* Variables globales de proceso ******************/
uint8_t cont = 0;
_Bool BND = 1;
char bufLCD[20];

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	EXTIs_Config();

	LCD_Inicializar();
	delay_ms(1);

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		if(BND){
			BND = 0;
			sprintf(bufLCD,"Cuenta: %3d",cont);
			LCD_PonerCursorRC(0,0);
			LCD_EnviarCadena(bufLCD);
			delay_ms(100);
		}
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void EXTI3_IRQHandler(void){
	delay_ms(2);
	if(!GPIO_ReadPin(chA) && GPIO_ReadPin(chB))	 cont++;
	if(!GPIO_ReadPin(chA) && !GPIO_ReadPin(chB)) cont--;
	BND = 1;
	EXTI->PR |= EXTI_PR_PR3;
}

void EXTI1_IRQHandler(void){
	cont = 0;
	BND = 1;
	EXTI->PR |= EXTI_PR_PR1;
}
//====================================================================


