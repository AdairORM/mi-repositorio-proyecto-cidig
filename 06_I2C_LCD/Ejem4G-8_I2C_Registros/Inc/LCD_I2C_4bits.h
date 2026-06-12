/*
 * LCD_4bits.h
 *
 *  Created on: Oct 16, 2025
 *      Author: ignacio
 */

/********************* Constantes de compilador *********************/
#define LCD_DIRECC	0x27
#define	LCD_PIN_RS	(0b00000001)	//PCF8574 -> P0
#define LCD_PIN_RW	(0b00000010)	//PCF8574 -> P1
#define	LCD_PIN_EN 	(0b00000100)	//PCF8574 -> P2
#define LCD_BLIGHT	(0b00001000)	//PCF8574 -> P3
#define	LCD_PINS_D 	(0b11110000)	//PCF8574 -> [P7 P6 P5 P4]

/***************** Prototipos de funciones a utilizar ***************/
void LCD_PulsoEnable(uint8_t buffer);
void LCD_EnviarNibble(uint8_t nibble);
void LCD_EnviarByte(uint8_t byte, uint8_t es_dato);
void LCD_PonerCursorRC(uint8_t renglon, uint8_t columna);
void LCD_EnviarCaracter(unsigned char c);
void LCD_EnviarCadena(const char * cadena);
void LCD_Inicializar(void);
void LCD_Limpiar(void);
