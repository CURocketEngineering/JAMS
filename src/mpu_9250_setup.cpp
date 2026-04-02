#include "mpu_9250_setup.h"

/**
 * @brief Sets up the I2C configuration and initializes the MPU9250 sensor.
 * 
 * @param mpu Reference to the Adafruit_MPU9250 object.
 * @return true if initialization was successful, false otherwise.
 */
bool setupMPU(Adafruit_MPU9250 &mpu) {
    // 1. Assign the hardware pins for the Nucleo-L412KB
    // We map the I2C SCL and SDA to the corresponding pins defined in the header.
    Wire.setSCL(I2C_SCL);
    Wire.setSDA(I2C_SDA);
    Wire.begin();

    // 2. Try to find the chip
    // The library's begin() method returns 0 on success. 
    // Thus, if the return value is NOT 0, the initialization failed.
    if (mpu.begin() != 0) {
        // [LOG] MPU initialization failed
        return false; 
    }

    // 3. Configure the sensor
    // Set Accelerometer Range (8G provides a good balance of sensitivity and scale)
    mpu.setAccelerometerRange(MPU9250_RANGE_8_G);
    
    // Set Gyroscope Range (500 Degrees per second)
    mpu.setGyroRange(MPU9250_RANGE_500_DEG);

    // Set Gyroscope filter bandwidth to 20Hz for smoother readings
    mpu.setGyroFilterBandwidth(MPU9250_GYRO_BAND_20_HZ);

    // Set Accelerometer filter bandwidth to 20Hz for smoother readings
    mpu.setAccelFilterBandwidth(MPU9250_ACCEL_BAND_20_HZ);

    return true; // Return true indicating successful setup
}
