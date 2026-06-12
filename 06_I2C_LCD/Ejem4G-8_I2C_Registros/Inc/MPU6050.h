/*
 * MPU6050.h
 *
 *  Created on: 22 may 2026
 *      Author: ignacio
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

//Dirección del dispositivo
#define Dir_MPU6050 0x68

//Dirección del registro para el reinicio del dispositivo
#define MPU6050_PWR_MGMT_1 	0x6B

//Direcciones de los registros del acelerómetro
#define MPU6050_ACCEL_XOUT_H 0x3B
#define MPU6050_ACCEL_YOUT_H 0x3D
#define MPU6050_ACCEL_ZOUT_H 0x3F

//Dirección del registro del sensor de temperatura
#define MPU6050_TEMP_OUT_H 0x41

//Direcciones de los registros del giroscopio
#define MPU6050_GYRO_XOUT_H 0x43
#define MPU6050_GYRO_YOUT_H 0x45
#define MPU6050_GYRO_ZOUT_H 0x47

/***************** Prototipos de funciones a utilizar ***************/
void MPU6050_Inicializar(void);
void MPU6050_LeerAcelerometro(float *ax, float *ay, float *az);
void MPU6050_LeerGiroscopio(float *gx, float *gy, float *gz);
float MPU6050_LeerTemperatura(void);

#endif /* INC_MPU6050_H_ */
