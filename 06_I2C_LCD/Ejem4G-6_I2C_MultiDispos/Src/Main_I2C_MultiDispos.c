/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4G-6
* Nombre del ejercicio	: I2C Multi - Dispositivos
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Comunicación serial síncrona (I2C)
* Fecha de entrega		:

* Descripción:
	Diseñar un programa en lenguaje C con controladores CMSIS, en el
	que se enciendan los LEDs conectados a los puertos del m
	icrocontrolador de acuerdo con las entradas activas en un
	expansor de E/S PCF8574 (0x20), y a su vez, se visualice un c
	ontador de 8 bits mediante los LEDs conectados a un segundo
	expansor de E/S PCF8574 (0x21).
	Adicionalmente, se hará uso del pin INT del PCF8574 (0x20) para
	leer el dato solo cuando ocurra un cambio de estado en los
	interruptores.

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
#include "TIMx_Config.h"
#include "I2C_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/
#define DIR_PCF8574_R  0x20
#define DIR_PCF8574_W  0x21

/******************* Variables globales de proceso ******************/
uint8_t dato_Rx = 0, cont = 0;
uint8_t BN1 = 1, BN2 = 1;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	EXTI1_Config();
	TIM11_Config();
	I2C1_Inicializar_Maestro();
    delay_ms(1);

    //Liberar pines del PCF8574_R
    I2C1_Start();
    I2C1_EnviarDirR_W(DIR_PCF8574_R,W);
    I2C1_EscribirByte(0xFF);
    I2C1_Stop();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		if(BN1){
			I2C1_Start();
			I2C1_EnviarDirR_W(DIR_PCF8574_R,R);
			dato_Rx = I2C1_LeerByte_NACK();
			I2C1_Stop();
			MostrarByte(dato_Rx);
			BN1 = 0;
		}

		if(BN2){
			I2C1_Start();
			I2C1_EnviarDirR_W(DIR_PCF8574_W,W);
			I2C1_EscribirByte(cont);
			I2C1_Stop();
			BN2 = 0;
		}
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void EXTI1_IRQHandler(void){
	BN1 = 1;
	EXTI->PR |= EXTI_PR_PR1;
}

void TIM1_TRG_COM_TIM11_IRQHandler(){
	cont++;
	BN2 = 1;
	TIM11->SR &=~ TIM_SR_UIF;
}
//====================================================================


