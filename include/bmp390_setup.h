#ifndef BMP390_SETUP_H
#define BMP390_SETUP_H

#include <Adafruit_BMP3XX.h>
#include <Wire.h>

// I2C addresses for BMP390 can be 0x77 (default) or 0x76
#define BMP390_I2CADDR_DEFAULT 0x77
#define BMP390_I2CADDR_ALT 0x76

/**
 * @brief Sets up the I2C configuration and initializes the BMP390 sensor.
 * 
 * @param bmp Reference to the Adafruit_BMP3XX object.
 * @return true if initialization was successful, false otherwise.
 */
bool setupBMP(Adafruit_BMP3XX &bmp);

#endif // BMP390_SETUP_H