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

    Serial.println("[LOG] I2C Bus initialized. Searching for I2C devices...");
    
    // Verbose comment: Run a quick I2C scanner to diagnose hardware issues.
    Serial.println("[LOG] --- Starting I2C Bus Scan ---");
    int devices_found = 0;
    uint8_t found_address = 0;
    
    for (byte address = 1; address < 127; ++address) {
        Wire.beginTransmission(address);
        byte error = Wire.endTransmission();
        if (error == 0) {
            Serial.print("[LOG] I2C device found at address 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
            devices_found++;
            
            // Check if it's one of the common MPU6050 addresses
            if (address == 0x68 || address == 0x69) {
                found_address = address;
            }
        } else if (error == 4) {
            Serial.print("[WARN] Unknown error at address 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
        }
    }
    Serial.println("[LOG] --- I2C Bus Scan Complete ---");

    if (devices_found == 0) {
        Serial.println("[ERROR] No I2C devices found! Check wiring (D4=SDA, D5=SCL), power, and pull-up resistors.");
        return false;
    }

    if (found_address == 0) {
        Serial.println("[ERROR] I2C devices were found, but none at typical MPU6050 addresses (0x68 or 0x69).");
        Serial.println("[HELP] Because the BMP390 was found (0x77), your I2C bus works! The issue is isolated to the MPU6500 hardware.");
        Serial.println("[HELP] 1. Check Power: Ensure the MPU6500 VCC and GND are securely connected.");
        Serial.println("[HELP] 2. I2C Mode: If your MPU6500 breakout has a CS (Chip Select) or NCS pin, it MUST be tied to VCC (3.3V) to force I2C mode. If left floating, it may default to SPI and ignore the I2C bus.");
        Serial.println("[HELP] 3. Address Pin: Ensure the AD0 pin is wired securely to GND (0x68) or VCC (0x69). If left floating, its address will rapidly change or be undefined.");
        return false;
    }

    // Verbose comment: Read the WHO_AM_I register (0x75) manually to verify chip identity.
    // The MPU6050 datasheet states the default value should be 0x68.
    Serial.print("[LOG] Manually reading WHO_AM_I register (0x75) at 0x");
    Serial.println(found_address, HEX);
    
    Wire.beginTransmission(found_address);
    Wire.write(0x75); // WHO_AM_I register
    if (Wire.endTransmission(false) == 0) {
        Wire.requestFrom((uint8_t)found_address, (uint8_t)1);
        if (Wire.available()) {
            uint8_t who_am_i = Wire.read();
            Serial.print("[LOG] WHO_AM_I register returned: 0x");
            Serial.println(who_am_i, HEX);
            
            if (who_am_i != 0x68 && who_am_i != 0x70 && who_am_i != 0x71 && who_am_i != 0x73) {
                Serial.println("[WARN] *** DEVICE ID MISMATCH ***");
                Serial.println("[WARN] WHO_AM_I is NOT recognized! The Adafruit MPU6050 library expects 0x68 (MPU6050), 0x70 (MPU6500), 0x71 (MPU9250), or 0x73 (MPU9255).");
                Serial.println("[HELP] If this is an unknown ID, the library's begin() method will deliberately fail.");
            } else {
                Serial.print("[LOG] Chip identity confirmed. (Supported ID: 0x");
                Serial.print(who_am_i, HEX);
                Serial.println(")");
            }
        }
    } else {
        Serial.println("[ERROR] Failed to communicate while reading WHO_AM_I register.");
    }

    // Verbose comment: Manually reset and wake up the sensor before handing it to the library.
    // According to the MPU6050 datasheet, writing 0x80 to PWR_MGMT_1 (0x6B) resets the device,
    // and writing 0x00 wakes it up (clears the SLEEP bit).
    Serial.println("[LOG] Issuing manual hardware reset and wake-up sequence...");
    Wire.beginTransmission(found_address);
    Wire.write(0x6B); // PWR_MGMT_1
    Wire.write(0x80); // Bit 7: DEVICE_RESET
    Wire.endTransmission();
    delay(100); // Allow time for reset to complete

    Wire.beginTransmission(found_address);
    Wire.write(0x6B); // PWR_MGMT_1
    Wire.write(0x00); // Clear SLEEP bit (0), set clock to internal 8MHz
    Wire.endTransmission();
    delay(100); // Allow oscillator to stabilize

    Serial.print("[LOG] Attempting Adafruit library initialization at I2C address 0x");
    Serial.println(found_address, HEX);

    // Call begin with the exact discovered address and the Wire object we initialized
    if (!mpu.begin(found_address, &Wire)) {
        Serial.println("[ERROR] CRITICAL: Adafruit_MPU6050::begin() failed.");
        Serial.println("[HELP] This typically means the WHO_AM_I register does not match 0x68.");
        return false;
    }

    Serial.println("[LOG] MPU6050 successfully initialized by Adafruit library.");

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
