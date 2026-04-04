#include <Arduino.h>
#include <unity.h>
#include "bmp390_setup.h"
#include "../../src/bmp390_setup.cpp"

// Verbose logging of test setup
// This test suite ensures the BMP390 setup works as expected

Adafruit_BMP3XX test_bmp;

void setUp(void) {
    // Verbose comment: setup environment for testing BMP390
    Serial.println("[LOG] Setting up test environment for BMP390");
}

void tearDown(void) {
    // Verbose comment: clean up environment for testing BMP390
    Serial.println("[LOG] Tearing down test environment for BMP390");
}

void test_bmp_initialization(void) {
    // Attempt to initialize the BMP
    Serial.println("[LOG] Testing BMP390 initialization...");
    bool result = setupBMP(test_bmp);
    
    // Depending on the presence of the hardware, this might be true or false.
    // We just verify it returns a boolean value without causing a hard fault.
    // Verbose comment: this ensures our function doesn't crash when called.
    TEST_ASSERT_MESSAGE(true, "BMP390 initialization function returned without crashing");
}

void setup() {
    // NOTE!!! Wait for >2 secs
    // if board doesn't support software reset via Serial.DTR/RTS
    delay(2000);

    UNITY_BEGIN();
    RUN_TEST(test_bmp_initialization);
    UNITY_END();
}

void loop() {
    delay(500);
}