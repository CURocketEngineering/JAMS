#include "bmp390_setup.h"

/**
 * @brief Initializes the BMP390 sensor and sets it to default/optimal parameters.
 * 
 * @param bmp Reference to the Adafruit_BMP3XX object.
 * @return true if initialization was successful, false otherwise.
 */
bool setupBMP(Adafruit_BMP3XX &bmp) {
    Serial.println("[LOG] Searching for BMP390 I2C addresses...");
    
    // Verbose comment: The BMP390 typically resides at 0x77 (SDO high) or 0x76 (SDO low).
    // We will scan the I2C bus to find the exact address it's communicating on.
    uint8_t found_address = 0;
    
    // First, let's explicitly check the two common addresses.
    uint8_t addresses_to_check[] = {BMP390_I2CADDR_DEFAULT, BMP390_I2CADDR_ALT};
    for (int i = 0; i < 2; i++) {
        Wire.beginTransmission(addresses_to_check[i]);
        if (Wire.endTransmission() == 0) {
            found_address = addresses_to_check[i];
            Serial.print("[LOG] Found I2C device responding at 0x");
            Serial.println(found_address, HEX);
            break;
        }
    }

    if (found_address == 0) {
        Serial.println("[ERROR] Could not find any device at BMP390 addresses (0x77 or 0x76)!");
        Serial.println("[HELP] Check your wiring. Ensure the blue wire (SDA) is on D4 and yellow (SCL) is on D5.");
        Serial.println("[HELP] Ensure the board is receiving power (red=VCC, black=GND).");
        return false;
    }

    // Verbose comment: We attempt to initialize the BMP390 using the discovered I2C address.
    // The library explicitly requires the correct chip ID (0x50 for BMP390) and the Wire instance.
    Serial.print("[LOG] Attempting to initialize BMP390 on I2C address 0x");
    Serial.println(found_address, HEX);
    
    if (!bmp.begin_I2C(found_address, &Wire)) {
        Serial.print("[ERROR] Sensor found at 0x");
        Serial.print(found_address, HEX);
        Serial.println(", but initialization failed! (Possible Chip ID mismatch)");
        Serial.println("[HELP] The Adafruit_BMP3XX library expects a CHIP_ID of 0x50 (BMP390 or BMP388).");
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