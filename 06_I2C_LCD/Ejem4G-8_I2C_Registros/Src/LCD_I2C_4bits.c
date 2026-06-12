/*
 * LCD_4bits.c
 *
 *  Created on: Oct 16, 2025
 *      Author: ignacio
 */

#include "stm32f4xx.h"
#include "I2C_Config.h"
#include "LCD_I2C_4bits.h"
#include "Funciones.h"

/************* Desarrollo de los prototipos de funciones ************/
void LCD_PulsoEnable(uint8_t buffer_en){
	I2C1_Start();
	I2C1_EnviarDirR_W(LCD_DIRECC,W);

	buffer_en &= ~LCD_PIN_EN;
	I2C1_EscribirByte(buffer_en);

	buffer_en |= LCD_PIN_EN;
	I2C1_EscribirByte(buffer_en);
	delay_us(1);

	buffer_en &= ~LCD_PIN_EN;
	I2C1_EscribirByte(buffer_en);

	I2C1_Stop();
	delay_us(100);
}

void LCD_EnviarNibble(uint8_t buffer){
	buffer |= LCD_BLIGHT;
	buffer &= ~LCD_PIN_RW;
	LCD_PulsoEnable(buffer);
}

void LCD_EnviarByte(uint8_t byte, uint8_t es_dato){
	if(es_dato){
		LCD_EnviarNibble( (byte & 0xF0) 	  | LCD_PIN_RS);
		LCD_EnviarNibble(((byte & 0x0F) << 4) | LCD_PIN_RS);
	}
	else{
		LCD_EnviarNibble(  (byte & 0xF0) 	   & (~LCD_PIN_RS) );
		LCD_EnviarNibble( ((byte & 0x0F) << 4) & (~LCD_PIN_RS) );
	}
}

void LCD_PonerCursorRC(uint8_t renglon, uint8_t columna){
	uint8_t offsets[] = {0x00,0x40,0x14,0x54}; //20x4
	LCD_EnviarByte(0x80 | (offsets[renglon] + columna),0);
	delay_us(500);
}

void LCD_EnviarCaracter(unsigned char c){
	LCD_EnviarByte(c,1);
}

void LCD_EnviarCadena(const char * cadena){
	while(*cadena){
		LCD_EnviarCaracter(*cadena);
		cadena++;
	}
}

void LCD_Inicializar(void){
	delay_ms(50);
	LCD_EnviarNibble(0x03 << 4);
	delay_ms(5);
	LCD_EnviarNibble(0x03 << 4);
	delay_ms(5);
	LCD_EnviarNibble(0x03 << 4);
	delay_ms(1);
	LCD_EnviarNibble(0x02 << 4);

	LCD_EnviarByte(0x28,0); //Función: 4-bit, 2 líneas, 5x8
	LCD_EnviarByte(0x0C,0);	//Display ON, cursor OFF
	LCD_EnviarByte(0x06,0);	//Modo entrada
	LCD_Limpiar(); //Clear display
}

void LCD_Limpiar(void){
	LCD_EnviarByte(0x01,0);
	delay_ms(2);
}
