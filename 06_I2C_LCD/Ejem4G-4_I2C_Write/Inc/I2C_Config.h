/*
 * I2C_Config.h
 *
 *  Created on: 11 may 2026
 *      Author: ignacio
 */
#define R	1
#define W	0

//Prototipos de funciones a utilizar
void I2C1_Inicializar_Maestro(void);
void I2C1_Start(void);
void I2C1_Stop(void);
void I2C1_EnviarDirR_W(uint8_t dir, uint8_t r_w);
void I2C1_EscribirByte(uint8_t byte);



