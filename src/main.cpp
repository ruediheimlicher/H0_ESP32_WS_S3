#include <Arduino.h>
#include <inttypes.h>
#include <stdlib.h>

#include "main.h"
#include "defines.h"

#include <Wire.h>

#include "analog.h"

#include <RF24.h>

#include <SPI.h>
//#include <Bounce2.h>
#include "gpio_MCP23S17.h"
#include <EEPROM.h>
#include <Adafruit_SSD1306.h>
#include <elapsedMillis.h>

RF24 radio(CE_PIN, CSN_PIN);
uint16_t errcounter = 0;
uint16_t errcounterA = 0;
uint16_t errcounterB = 0;
uint16_t errcounterC = 0;
uint16_t radiocounter = 0;
const uint64_t pipeOut = 0xABCDABCD71LL; // NOTE: The address in the Transmitter and Receiver code must be the same "0xABCDABCD71LL" | Verici ve Alıcı kodundaki adres aynı olmalıdır

// ********************
// ACK data ***********
uint8_t ackData[4] = {31, 32, 33, 34};
// ********************
// ********************

elapsedMillis zeitintervall;
elapsedMillis sinceLastBlink = 0;

uint8_t taste = 'X';

Signal data;


uint16_t lerp(uint16_t a, uint16_t b, float t)
{
   return a * (1 - t) + b * t;
}

uint16_t lerpint(uint16_t a, uint16_t b, uint16_t t)
{
   /*
   Use an integer for your parameter F, with F from 0 to 1024 instead of a float from 0 to 1. Then you can just do:
  */
   return (a * (1024 - t) + b * t) >> 10;
}




void ResetData()
{
   data.task = 0;
   data.A = 127; // pot
   data.B = 127;
   data.C = 127;
}

#define LED_PIN 38

uint16_t counter = 0;

void setup() {
    pinMode(LED_PIN, OUTPUT);

    Serial.begin(115200);
    delay(2000);

    Serial.println("ESP32-S3 gestartet");

    init_analog();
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