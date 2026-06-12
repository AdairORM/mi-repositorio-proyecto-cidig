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

//Lectura para datos multi-byte
uint8_t I2C1_LeerByte_ACK(void);

/*	Lectura para el último byte de un dato multi-byte,
	o de un solo byte */
uint8_t I2C1_LeerByte_NACK(void);

//Función que escribe en un registro interno de un esclavo
void I2C1_EscribirRegistro(uint8_t dir_disp, uint8_t reg, uint8_t dato);

//Función que lee N bytes a partir de la dirección de un registro inicial
void I2C1_LeerRegistros(uint8_t dir_disp, uint8_t reg_ini, uint8_t *buffer, uint8_t nBytes);


