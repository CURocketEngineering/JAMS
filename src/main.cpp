#include <Arduino.h> 

#define DEBUG_LED PA9 

void setup()
{

    pinMode(PA9, OUTPUT)

}

void loop()
{    
    digitalWrite(PA9, !digitalRead(DEBUG_LED));
    sleep(100);
}
