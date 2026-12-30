/**
 * @file    mpu6050.h
 * @author  Charles McCampbell-Hill (charlesmchill@gmail.com)
 * @brief   Declares driver functions for the mpu6050 IMU sensor.
 * @date    2026-12-30
 *
 * @copyright Probably no copyright needed here
 */

#ifndef MPU6050_H
#define MPU6050_H

#include <zephyr/kernel.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/byteorder.h>

static const struct i2c_dt_spec imu = I2C_DT_SPEC_GET(DT_NODELABEL(mpu6050));

typedef struct {
    int16_t ax, ay, az;
    int16_t temp;
    int16_t gx, gy, gz;
} mpu_reading_t;


/**
 * Initialize the MPU6050 Sensor
 */
int mpu6050_init(void);

/**
* Returns array containing raw output data: ax, ay, az, temp, gx, gy, gz
*/
int mpu6050_read_raw(int16_t out[7]);

/**
 * Reads sensor data into struct containing acceleration, temp, and gyro fields.
 */
int mpu6050_read(mpu_reading_t *reading);

/**
 * Prints the values within an MPU reading struct.
 */
void print_reading(const mpu_reading_t *reading);

#endif
