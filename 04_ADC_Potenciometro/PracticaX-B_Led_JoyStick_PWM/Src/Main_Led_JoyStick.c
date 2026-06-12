/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número del ejercicio	: Ejercicio 4F-5
* Nombre del ejercicio	: Control de LEDs con JoyStick KY-023
* Autor(es)				: Ignacio Rangel Fuerte
* Asignatura			: Circuitos Digitales
* Grupo					:
* Tema					: Programación de Microcontroladores
* Subtema				: Convertidor Analógico - Digital (ADC)
* Fecha de entrega		:

* Descripción:
	Diseñar un programa en lenguaje C con controladores CMSIS, que
	controle el encendido de cuatro LEDs de acuerdo con la posición
	del JoyStick KY-023. Se manejarán 8 posiciones: norte, sur, este,
	oeste y sus correspondientes intermedios.
	Cuando la dirección es simple (N,S,E,O) el LED enciende al 100%.
	Cuando la dirección es compuesta (NE,SE,SO,NO) los dos LEDs
	encienden al 50%. Se incluye transición gradual (fade) mediante
	PWM por hardware con TIM1.

	Tabla de comportamiento:
	Posición | D4(O) | D3(S) | D2(E) | D1(N)
	   N     |  0%   |  0%   |  0%   | 100%
	   NE    |  0%   |  0%   |  50%  |  50%
	   E     |  0%   |  0%   | 100%  |  0%
	   SE    |  0%   |  50%  |  50%  |  0%
	   S     |  0%   | 100%  |  0%   |  0%
	   SO    |  50%  |  50%  |  0%   |  0%
	   O     | 100%  |  0%   |  0%   |  0%
	   NO    |  50%  |  0%   |  0%   |  50%

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- JoyStick VRx (eje X) en PB0  -> ADC1 canal 8 -> E/O
	- JoyStick VRy (eje Y) en PA6  -> ADC1 canal 6 -> N/S
	- LED D1 (Norte)  en PA8  -> TIM1_CH1 AF1
	- LED D2 (Este)   en PA9  -> TIM1_CH2 AF1
	- LED D3 (Sur)    en PA10 -> TIM1_CH3 AF1
	- LED D4 (Oeste)  en PA11 -> TIM1_CH4 AF1
	- Umbrales (12 bits, Vref=3.3V):
	    UMBRAL_ALTO = 3071  (centro 2047 + 1024)
	    UMBRAL_BAJO = 1023  (centro 2047 - 1024)
	- PWM por hardware: PSC=7, ARR=999 -> 2kHz, 1000 pasos
	- Duty 100% -> CCRx = 1000
	- Duty  50% -> CCRx = 500
	- Duty   0% -> CCRx = 0
	- TIM11: 20 ms -> respuesta rapida al joystick
	- PASO_FADE = 50 -> fade de 0 a 100% en ~400 ms

====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"
#include "GPIO_Config.h"
#include "ADC_Config.h"
#include "TIMx_Config.h"
#include "Funciones.h"

/********************* Constantes de compilador *********************/
#define UMBRAL_ALTO   3071U
#define UMBRAL_BAJO   1023U
#define DUTY_FULL     1000U
#define DUTY_HALF      500U
#define DUTY_OFF         0U
#define PASO_FADE       50U

/******************* Variables globales de proceso ******************/
uint16_t val_VRy = 0, val_VRx = 0;
uint8_t  BN1 = 0, BN2 = 0;

// Brillo objetivo por canal (0 a 1000)
uint16_t target_D1 = 0, target_D2 = 0, target_D3 = 0, target_D4 = 0;

// Brillo actual por canal (se acerca gradualmente al target)
uint16_t duty_D1 = 0, duty_D2 = 0, duty_D3 = 0, duty_D4 = 0;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/
	uint8_t norte, sur, este, oeste;

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	GPIOB_Config();
	TIM1_Config();
	TIM11_Config();
	ADC1_Config();
	delay_us(5);

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		if(BN1){
			BN1 = 0;

			// Evalúa condiciones de cada dirección
			norte = (val_VRy > UMBRAL_ALTO) ? 1 : 0;
			sur   = (val_VRy < UMBRAL_BAJO)  ? 1 : 0;
			este  = (val_VRx > UMBRAL_ALTO) ? 1 : 0;
			oeste = (val_VRx < UMBRAL_BAJO)  ? 1 : 0;

			// Asigna duty objetivo según tabla
			// Dirección simple   -> 100% (DUTY_FULL = 1000)
			// Dirección compuesta -> 50% (DUTY_HALF = 500)
			// ====================================================================
			// EVALUACIÓN PARA EL LED D1 (NORTE) ---
			if (norte) {
			   // Si va al norte, revisamos si también se mueve a los lados (diagonales)
			    if (este || oeste) {
			        target_D1 = DUTY_HALF;  // Dirección compuesta (NE o NO) -> 50%
			    } else {
			        target_D1 = DUTY_FULL;  // Dirección simple (Norte puro) -> 100%
			    }
			} else {
			    target_D1 = DUTY_OFF;       // Si no va al norte, se apaga -> 0%
			}

			// EVALUACIÓN PARA EL LED D2 (ESTE) ---
			if (este) {
			    // Si va al este, revisamos si también se mueve arriba/abajo (diagonales)
			    if (norte || sur) {
			        target_D2 = DUTY_HALF;  // Dirección compuesta (NE o SE) -> 50%
			    } else {
			        target_D2 = DUTY_FULL;  // Dirección simple (Este puro) -> 100%
			    }
			} else {
			    target_D2 = DUTY_OFF;       // Si no va al este, se apaga -> 0%
			}

			// EVALUACIÓN PARA EL LED D3 (SUR) ---
			if (sur) {
			    // Si va al sur, revisamos si también se mueve a los lados (diagonales)
			    if (este || oeste) {
			        target_D3 = DUTY_HALF;  // Dirección compuesta (SE o SO) -> 50%
			    } else {
			        target_D3 = DUTY_FULL;  // Dirección simple (Sur puro) -> 100%
			    }
			} else {
			    target_D3 = DUTY_OFF;       // Si no va al sur, se apaga -> 0%
			}

			// EVALUACIÓN PARA EL LED D4 (OESTE) ---
			if (oeste) {
			    // Si va al oeste, revisamos si también se mueve arriba/abajo (diagonales)
			    if (norte || sur) {
			        target_D4 = DUTY_HALF;  // Dirección compuesta (NO o SO) -> 50%
			    } else {
			        target_D4 = DUTY_FULL;  // Dirección simple (Oeste puro) -> 100%
			    }
			} else {
			    target_D4 = DUTY_OFF;       // Si no va al oeste, se apaga -> 0%
			}
		}
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
void TIM1_TRG_COM_TIM11_IRQHandler(){
	// Dispara la conversión ADC
	ADC1->CR2 |= ADC_CR2_SWSTART;
	BN1 = 1;

	// Transición gradual: acerca duty actual al target en PASO_FADE
	if(duty_D1 < target_D1){
		duty_D1 += PASO_FADE;
		if(duty_D1 > target_D1) duty_D1 = target_D1;
	}
	else if(duty_D1 > target_D1){
		duty_D1 -= PASO_FADE;
		if(duty_D1 < target_D1) duty_D1 = target_D1;
	}

	if(duty_D2 < target_D2){
		duty_D2 += PASO_FADE;
		if(duty_D2 > target_D2) duty_D2 = target_D2;
	}
	else if(duty_D2 > target_D2){
		duty_D2 -= PASO_FADE;
		if(duty_D2 < target_D2) duty_D2 = target_D2;
	}

	if(duty_D3 < target_D3){
		duty_D3 += PASO_FADE;
		if(duty_D3 > target_D3) duty_D3 = target_D3;
	}
	else if(duty_D3 > target_D3){
		duty_D3 -= PASO_FADE;
		if(duty_D3 < target_D3) duty_D3 = target_D3;
	}

	if(duty_D4 < target_D4){
		duty_D4 += PASO_FADE;
		if(duty_D4 > target_D4) duty_D4 = target_D4;
	}
	else if(duty_D4 > target_D4){
		duty_D4 -= PASO_FADE;
		if(duty_D4 < target_D4) duty_D4 = target_D4;
	}

	// Actualiza registros CCR del TIM1 con el brillo actual
	TIM1->CCR1 = duty_D1;  // D1 Norte -> PA8
	TIM1->CCR2 = duty_D2;  // D2 Este  -> PA9
	TIM1->CCR3 = duty_D3;  // D3 Sur   -> PA10
	TIM1->CCR4 = duty_D4;  // D4 Oeste -> PA11

	TIM11->SR &= ~TIM_SR_UIF;  // Limpia bandera de interrupción
}

void ADC_IRQHandler(){
	uint16_t val_ADC = ADC1->DR;
	if(!BN2){
		val_VRx = val_ADC;  // Conversión: canal 8 (PB0) -> eje X
		BN2 = 1;
	}
	else{
		val_VRy = val_ADC;  // Conversión: canal 6 (PA6) -> eje Y
		BN2 = 0;
	}
}

//====================================================================
