#include "mpu_6050_setup.h"

/**
 * @brief Sets up the I2C configuration and initializes the MPU6050 sensor.
 * 
 * @param mpu Reference to the Adafruit_MPU6050 object.
 * @return true if initialization was successful, false otherwise.
 */
bool setupMPU(Adafruit_MPU6050 &mpu) {
    // Verbose comment: Assign the hardware pins for the Nucleo-L412KB
    // We map the I2C SCL and SDA to the corresponding pins defined in the header.
    Wire.setSCL(I2C_SCL);
    Wire.setSDA(I2C_SDA);
    Wire.begin();

    Serial.println("[LOG] I2C Bus initialized. Searching for MPU6050...");
    
    // Verbose comment: Run a quick I2C scanner to diagnose hardware issues.
    Serial.println("[LOG] --- Starting I2C Bus Scan ---");
    int devices_found = 0;
    for (byte address = 1; address < 127; ++address) {
        Wire.beginTransmission(address);
        byte error = Wire.endTransmission();
        if (error == 0) {
            Serial.print("[LOG] I2C device found at address 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
            devices_found++;
        } else if (error == 4) {
            Serial.print("[WARN] Unknown error at address 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
        }
    }
    if (devices_found == 0) {
        Serial.println("[ERROR] No I2C devices found! Check wiring (D4=SDA, D5=SCL), power, and pull-up resistors.");
    }
    Serial.println("[LOG] --- I2C Bus Scan Complete ---");

    // Verbose comment: Default I2C address for the MPU6050 is 0x68 (AD0 Low).
    if (!mpu.begin()) {
        Serial.println("[ERROR] CRITICAL: MPU6050 failed to initialize! Check connections.");
        return false;
    }

    Serial.println("[LOG] MPU6050 successfully initialized.");

    // Configure the sensor
    // Set Accelerometer Range (8G provides a good balance of sensitivity and scale)
    // Verbose comment: 8G range allows measurement of moderate impacts while retaining good resolution.
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    
    // Set Gyroscope Range (500 Degrees per second)
    // Verbose comment: 500 deg/s is ideal for standard motion tracking applications.
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);

    // Set filter bandwidth to 21Hz for smoother readings
    // Verbose comment: A 21Hz low-pass filter significantly reduces high-frequency vibration noise.
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    Serial.println("[LOG] MPU6050 Ranges and Bandwidth Filters configured successfully.");

    return true; // Return true indicating successful setup
}