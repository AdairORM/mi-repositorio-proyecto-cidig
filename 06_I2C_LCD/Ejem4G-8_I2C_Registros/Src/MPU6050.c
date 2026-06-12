/*
 * MPU6050.c
 *
 *  Created on: 22 may 2026
 *      Author: ignacio
 */
#include "stm32f4xx.h"
#include "MPU6050.h"
#include "I2C_Config.h"

void MPU6050_Inicializar(void){
	I2C1_EscribirRegistro(Dir_MPU6050,MPU6050_PWR_MGMT_1,0x00);
}
void MPU6050_LeerAcelerometro(float *ax, float *ay, float *az){
	uint8_t buffer[6];
	int16_t ax_crudo = 0, ay_crudo = 0, az_crudo = 0;
	I2C1_LeerRegistros(Dir_MPU6050, MPU6050_ACCEL_XOUT_H, buffer, 6);
	ax_crudo = (buffer[0] << 8) | buffer[1];
	ay_crudo = (buffer[2] << 8) | buffer[3];
	az_crudo = (buffer[4] << 8) | buffer[5];

	//ACCEL_CONFIG -> AF_SEL[1:0] = 0 -> +-2g -> 16384 LSB/g
	*ax = ax_crudo / 16384.0f;
	*ay = ay_crudo / 16384.0f;
	*az = az_crudo / 16384.0f;

}
void MPU6050_LeerGiroscopio(float *gx, float *gy, float *gz){
	uint8_t buffer[6];
	int16_t gx_crudo = 0, gy_crudo = 0, gz_crudo = 0;
	I2C1_LeerRegistros(Dir_MPU6050, MPU6050_GYRO_XOUT_H, buffer, 6);
	gx_crudo = (buffer[0] << 8) | buffer[1];
	gy_crudo = (buffer[2] << 8) | buffer[3];
	gz_crudo = (buffer[4] << 8) | buffer[5];

	//GYRO_CONFIG -> FS_SEL[1:0] = 0 -> +-250°/s -> 131 LSB/(°/s)
	*gx = gx_crudo / 131.0f;
	*gy = gy_crudo / 131.0f;
	*gz = gz_crudo / 131.0f;
}
float MPU6050_LeerTemperatura(void){
	uint8_t buffer[2];
	int16_t temperatura_crudo = 0;
	I2C1_LeerRegistros(Dir_MPU6050, MPU6050_TEMP_OUT_H, buffer, 2);
	temperatura_crudo = (buffer[0] << 8) | buffer[1];

	return (temperatura_crudo / 340.0f) + 36.53f;
}

