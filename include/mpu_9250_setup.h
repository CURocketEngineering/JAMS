#ifndef MY_MPU_H
#define MY_MPU_H

#include <Adafruit_MPU9250.h>
#include <Wire.h>

// Define your pins here
// Verbose Comment: I2C_SDA is now set to physical pin D4 per user request
#define I2C_SDA D4
// Verbose Comment: I2C_SCL is now set to physical pin D5 per user request
#define I2C_SCL D5

bool setupMPU(Adafruit_MPU9250 &mpu);

#endif