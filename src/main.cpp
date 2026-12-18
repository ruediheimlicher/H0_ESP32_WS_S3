#include <Arduino.h>

#include "defines.h"

#include <Wire.h>


#define LED_PIN 38

uint16_t counter = 0;

void setup() {
    pinMode(LED_PIN, OUTPUT);

    Serial.begin(115200);
    delay(2000);

    Serial.println("ESP32-S3 gestartet");
}

void loop() {
    //digitalWrite(LED_PIN, HIGH);
    //Serial.print(counter);
    //Serial.println("\tLED EIN ");
    //delay(50);
    counter+= 1;
    if (counter > 0xAFF)
    {
        counter = 0;
        digitalWrite(LED_PIN, !(digitalRead(LED_PIN)));
    }

    //digitalWrite(LED_PIN, LOW);
    //Serial.println("LED AUS");
    //delay(50);
}