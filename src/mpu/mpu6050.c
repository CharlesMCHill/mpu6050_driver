/**
 * @file    mpuc
 * @author  Your Name (you@example.com)
 * @brief   Brief description of what this file does.
 * @date    2026-12-30
 *
 * @copyright Copyright (c) 2026 Your Name
 */

#include "mpu6050.h"

int mpu6050_init(void)
{
    // The chip's id
    uint8_t id;

    // Holds the result of I2C calls
    int err;

    // Check if the device exists
    if (!i2c_is_ready_dt(&imu)) return -ENODEV;

    // Set the chip's id
    err = i2c_reg_read_byte_dt(&imu, 0x75, &id);
    if (err) return err;
    if (id != 0x68) return -ENODEV;

    // Wake the sensor
    err = i2c_reg_write_byte_dt(&imu, 0x6B, 0x01);
    if (err) return err;
    k_msleep(100);

    // Set the gyro range to ±250 °/s
    err = i2c_reg_write_byte_dt(&imu, 0x1B, 0x00);
    if (err) return err;

    // Set the gyro range to ±2g and return
    return i2c_reg_write_byte_dt(&imu, 0x1C, 0x00);   /* ±2 g */
}

int mpu6050_read_raw(int16_t out[7])
{
    // 7 raw data values * 2 (high and low bit)
    uint8_t buf[14];
    int err = i2c_burst_read_dt(&imu, 0x3B, buf, sizeof(buf));
    if (err) return err;

    for (int i = 0; i < 7; i++) {
        out[i] = (int16_t)sys_get_be16(&buf[2 * i]);
    }
    return 0;
}

int mpu6050_read(mpu_reading_t *reading)
{
    // 7 raw data values * 2 (high and low bit)
    uint8_t buf[14];
    int err = i2c_burst_read_dt(&imu, 0x3B, buf, sizeof(buf));
    if (err) return err;

    reading->ax   = (int16_t)sys_get_be16(&buf[0]);
    reading->ay   = (int16_t)sys_get_be16(&buf[2]);
    reading->az   = (int16_t)sys_get_be16(&buf[4]);
    reading->temp = (int16_t)sys_get_be16(&buf[6]);
    reading->gx   = (int16_t)sys_get_be16(&buf[8]);
    reading->gy   = (int16_t)sys_get_be16(&buf[10]);
    reading->gz   = (int16_t)sys_get_be16(&buf[12]);
    return 0;
}

void print_reading(const mpu_reading_t *reading)
{
    printk("Accel X: %d\n", reading->ax);
    printk("Accel Y: %d\n", reading->ay);
    printk("Accel Z: %d\n", reading->az);
    printk("Temp:    %d\n", reading->temp);
    printk("Gyro X:  %d\n", reading->gx);
    printk("Gyro Y:  %d\n", reading->gy);
    printk("Gyro Z:  %d\n", reading->gz);
}