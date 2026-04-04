#include <Arduino.h>
#include "mpu_9250_setup.h"

/**
 * @brief Sets up the I2C configuration and initializes the MPU9250 sensor.
 * 
 * @param mpu Reference to the Adafruit_MPU9250 object.
 * @return true if initialization was successful, false otherwise.
 */
bool setupMPU(Adafruit_MPU9250 &mpu) {
    // Verbose comment: Assign the hardware pins for the Nucleo-L412KB
    // We map the I2C SCL and SDA to the corresponding pins defined in the header.
    Wire.setSCL(I2C_SCL);
    Wire.setSDA(I2C_SDA);
    Wire.begin();

    Serial.println("[LOG] I2C Bus initialized. Searching for MPU9250...");
    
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

    // Verbose comment: Common I2C addresses for the MPU9250 are 0x68 (AD0 Low) and 0x69 (AD0 High).
    // We will attempt to initialize using both addresses to ensure robustness.
    uint8_t addresses[] = {0x68, 0x69};
    int mpu_status = -1;
    uint8_t found_address = 0;

    for (int i = 0; i < 2; i++) {
        Serial.print("[LOG] Attempting MPU9250 init at I2C address 0x");
        Serial.println(addresses[i], HEX);
        
        // The library's begin() method returns 0 on success.
        mpu_status = mpu.begin(addresses[i]);
        if (mpu_status == 0) {
            found_address = addresses[i];
            break; // Success!
        } else {
            // Verbose logging: Decode the specific failure code returned by the library.
            Serial.print("[WARN] Init failed at address 0x");
            Serial.print(addresses[i], HEX);
            Serial.print(" with error code: ");
            Serial.println(mpu_status);
            
            if (mpu_status == 1) Serial.println("      -> Code 1: Sensor not found on I2C bus at this address.");
            if (mpu_status == 2) Serial.println("      -> Code 2: MPU9250 Device ID mismatch (possibly an MPU9255, which has ID 0x73 instead of 0x71).");
            if (mpu_status == 3) Serial.println("      -> Code 3: AK8963 Magnetometer Device ID mismatch or not found (Bypass mode failed).");
            if (mpu_status == 4) Serial.println("      -> Code 4: Core sensor initialization failed.");
        }
    }

    if (mpu_status != 0) {
        Serial.println("[ERROR] CRITICAL: MPU9250 failed to initialize on all known addresses!");
        return false; 
    }

    Serial.print("[LOG] MPU9250 successfully initialized at address 0x");
    Serial.println(found_address, HEX);

    // Reset the MPU9250 to its default values
    // Verbose comment: Resetting the sensor ensures we start with a clean slate, removing any residual configurations before continuing.
    mpu.reset();
    Serial.println("[LOG] MPU9250 successfully reset to default values.");

    // 3. Configure the sensor
    // Set Accelerometer Range (8G provides a good balance of sensitivity and scale)
    // Verbose comment: 8G range allows measurement of moderate impacts while retaining good resolution.
    mpu.setAccelerometerRange(MPU9250_RANGE_8_G);
    
    // Set Gyroscope Range (500 Degrees per second)
    // Verbose comment: 500 deg/s is ideal for standard motion tracking applications.
    mpu.setGyroRange(MPU9250_RANGE_500_DEG);

    // Set Gyroscope filter bandwidth to 20Hz for smoother readings
    // Verbose comment: A 20Hz low-pass filter significantly reduces high-frequency vibration noise.
    mpu.setGyroFilterBandwidth(MPU9250_GYRO_BAND_20_HZ);

    // Set Accelerometer filter bandwidth to 20Hz for smoother readings
    // Verbose comment: Filtering accelerometer data ensures more stable gravity and linear acceleration vectors.
    mpu.setAccelFilterBandwidth(MPU9250_ACCEL_BAND_20_HZ);

    Serial.println("[LOG] MPU9250 Ranges and Bandwidth Filters configured successfully.");

    return true; // Return true indicating successful setup
}
