/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejemplo 4G-8
* Nombre del ejercicio	: Manejo de registros con I2C
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Comunicación serial síncrona (I2C)
* Fecha de entrega		:

* Descripción:
	Diseñar un programa en lenguaje C con controladores CMSIS que
	sea capaz de leer por el bus I2C, todos los datos de aceleración,
	velocidad angular y temperatura proporcionados por la unidad de
	medición inercial (Inertial Measurement Unit - IMU) MPU6050.
	Adicionalmente se mostrarán los valores mencionados mediante el
	mismo protocolo usando una LCD20x4 con PCF8574.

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
#include "LCD_I2C_4bits.h"
#include "MPU6050.h"
#include "stdio.h"
#include <math.h>

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/
char bufLCD[20];

float ax = 0.0f, ay = 0.0f, az = 0.0f;
float gx = 0.0f, gy = 0.0f, gz = 0.0f;
float temp = 0.0f;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/
	I2C1_Inicializar_Maestro();
    delay_ms(1);
    LCD_Inicializar();
    MPU6050_Inicializar();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		MPU6050_LeerAcelerometro(&ax, &ay, &az);
		MPU6050_LeerGiroscopio(&gx, &gy, &gz);
		temp = MPU6050_LeerTemperatura();

		LCD_PonerCursorRC(0,0);
		sprintf(bufLCD,"ax:% 1.1f  gx:% 3.03f",ax,gx);
		LCD_EnviarCadena(bufLCD);

		LCD_PonerCursorRC(1,0);
		sprintf(bufLCD,"ay:% 1.1f  gy:% 3.03f",ay,gy);
		LCD_EnviarCadena(bufLCD);

		LCD_PonerCursorRC(2,0);
		sprintf(bufLCD,"az:% 1.1f  gz:% 3.03f",az,gz);
		LCD_EnviarCadena(bufLCD);

		LCD_PonerCursorRC(3,0);
		sprintf(bufLCD,"Temp:% 3.1f[%cC]",temp,223);
		LCD_EnviarCadena(bufLCD);
		delay_ms(50);
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


