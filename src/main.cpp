#include <Arduino.h>
#include "mpu_6050_setup.h"
#include "bmp390_setup.h"
#include <SPI.h>
#include <SD.h>

/**
 * @file main.cpp
 * @brief Main execution file for MPU6050 and BMP390 sensor readout.
 * 
 * Provides verbose logging and continuous readout of the 
 * Accelerometer, Gyroscope, and Barometric/Temperature data.
 * 
 * Usage:
 * To build and flash this program onto the Nucleo-L412KB board, run:
 *   pio run -e nucleo_l412kb --target upload
 * 
 * To view the serial output, use:
 *   pio device monitor -b 115200
 * 
 * Examples of running the executable with help (if supported):
 *   ./program --help
 *   ./program -h
 */

Adafruit_MPU6050 mpu;
Adafruit_BMP3XX bmp;

// Declare pointers for specific sensor event interfaces
Adafruit_Sensor *accelerometer = nullptr;
Adafruit_Sensor *gyroscope = nullptr;

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    while (!Serial) delay(10); // Wait for Serial to become available

    // Verbose Comment: If we received "-h" or "--help" on serial, we could show a help menu here.
    // For embedded, we just print our startup banner.
    Serial.println("[LOG] System Boot. Initializing...");
    Serial.println("[HELP] Send '-h' or '--help' via serial to view available commands (mock-up feature).");

    // Setup the MPU6050. This function will return true on successful I2C init.
    if (!setupMPU(mpu)) {
        Serial.println("[ERROR] CRITICAL FAILURE: MPU6050 not found or failed to initialize!");
        // Verbose Comment: Updated help message to match physical pins D5 and D4
        Serial.println("[HELP] Check your wiring (SCL on D5, SDA on D4) and ensure the sensor is powered.");
        while (1) { delay(100); } // Halt execution
    }

    Serial.println("[LOG] MPU6050 Online and configured!");

    // Retrieve the sensor interfaces from the library
    // This allows us to cleanly fetch each measurement separately
    accelerometer = mpu.getAccelerometerSensor();
    gyroscope = mpu.getGyroSensor();

    // Setup the BMP390. This function will return true on successful I2C init.
    // Verbose Comment: The BMP390 initialization provides altitude and temperature data.
    if (!setupBMP(bmp)) {
        Serial.println("[ERROR] CRITICAL FAILURE: BMP390 not found or failed to initialize!");
        // Verbose Comment: Ensure the BMP390 is properly wired to the same I2C bus.
        Serial.println("[HELP] Check your wiring and ensure the BMP390 is powered.");
        while (1) { delay(100); } // Halt execution
    }

    Serial.println("[LOG] BMP390 Online and configured!");
}

void loop() {
    Serial.println("\n[LOG] === Reading Sensors ===");
    
    // Create struct instances to hold the event data
    sensors_event_t accel_event, gyro_event, temp_event;
    
    // Ensure all pointers are valid before dereferencing
    if (accelerometer && gyroscope) {
        
        // Populate the structs with the latest data from the MPU
        accelerometer->getEvent(&accel_event);
        gyroscope->getEvent(&gyro_event);
        
        // --- Verbose display of Accelerometer Data ---
        Serial.print("[DATA] Accel X: "); Serial.print(accel_event.acceleration.x);
        Serial.print(" m/s^2 \tY: "); Serial.print(accel_event.acceleration.y);
        Serial.print(" m/s^2 \tZ: "); Serial.print(accel_event.acceleration.z);
        Serial.println(" m/s^2");
        
        // --- Verbose display of Gyroscope Data ---
        Serial.print("[DATA] Gyro  X: "); Serial.print(gyro_event.gyro.x);
        Serial.print(" rad/s \tY: "); Serial.print(gyro_event.gyro.y);
        Serial.print(" rad/s \tZ: "); Serial.print(gyro_event.gyro.z);
        Serial.println(" rad/s");
        
    } else {
        Serial.println("[ERROR] Sensor pointers are null! Setup failed to retrieve them.");
    }
    
    // Perform a reading on the BMP390 sensor
    // Verbose comment: We fetch the latest temperature and pressure readings
    if (!bmp.performReading()) {
        Serial.println("[ERROR] Failed to perform reading on BMP390!");
    } else {
        // --- Verbose display of BMP390 Data ---
        Serial.print("[DATA] BMP390 Temp: "); Serial.print(bmp.temperature);
        Serial.println(" *C");
        Serial.print("[DATA] BMP390 Pres: "); Serial.print(bmp.pressure / 100.0);
        Serial.println(" hPa");
        Serial.print("[DATA] BMP390 Alt:  "); Serial.print(bmp.readAltitude(1013.25));
        Serial.println(" m");
    }

    // Pause before the next read loop
    delay(500);
}