#include "bmp390_setup.h"

/**
 * @brief Initializes the BMP390 sensor and sets it to default/optimal parameters.
 * 
 * @param bmp Reference to the Adafruit_BMP3XX object.
 * @return true if initialization was successful, false otherwise.
 */
bool setupBMP(Adafruit_BMP3XX &bmp) {
    // Verbose comment: We attempt to initialize the BMP390 using the predefined I2C address 0x77.
    // The library expects an address and a Wire instance.
    Serial.println("[LOG] Attempting to initialize BMP390 on I2C address 0x77...");
    
    if (!bmp.begin_I2C(BMP390_I2CADDR, &Wire)) {
        Serial.println("[ERROR] Could not find a valid BMP390 sensor at 0x77, check wiring!");
        return false;
    }

    Serial.println("[LOG] BMP390 successfully initialized.");

    // Set up oversampling and filter initialization
    // Verbose comment: Oversampling improves the resolution and reduces the noise of the measurements.
    // We set 8x for temperature and 4x for pressure as recommended for standard resolution.
    bmp.setTemperatureOversampling(BMP3_OVERSAMPLING_8X);
    bmp.setPressureOversampling(BMP3_OVERSAMPLING_4X);
    
    // Verbose comment: IIR filter helps to filter out short-term fluctuations in the pressure readings.
    // Coefficient of 3 is a good balance between response time and noise reduction.
    bmp.setIIRFilterCoeff(BMP3_IIR_FILTER_COEFF_3);
    
    // Verbose comment: Output data rate determines how often the sensor takes a measurement.
    // 50Hz provides a decent update rate for atmospheric changes.
    bmp.setOutputDataRate(BMP3_ODR_50_HZ);

    Serial.println("[LOG] BMP390 configuration completed.");
    return true;
}