#include <Arduino.h>
#include <inttypes.h>
#include <stdlib.h>

#include "main.h"
#include "defines.h"

#include <Wire.h>

#include "analog.h"

#include <RF24.h>

#include <SPI.h>
// #include <Bounce2.h>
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

volatile uint16_t timerintervall = TIMERINTERVALL;

// volatile uint16_t aktualcommand = 0;
unsigned int packetCount = 0;

volatile uint8_t usbtask = 0;
volatile uint8_t looptask = 0;

volatile uint8_t teensytask = 0;

volatile uint16_t commandarray0[32] = {0};

volatile uint16_t taskarray[8][32] = {0};

volatile uint16_t adressearray[4];
volatile uint16_t eepromadressearray[8][4];
volatile uint16_t speedarray[4];

volatile uint16_t loknummerTRITarray[4] = {0};
volatile uint8_t loknummer = 0;

volatile uint8_t speed = 0;
volatile uint8_t speed_raw = 0;

volatile uint8_t richtungcounter = 0; // mehrere richtungdatenpakete bei Richtungswechsel

volatile uint8_t richtungstatus = 0;
volatile uint8_t paketpause = PAUSE;
volatile uint8_t richtung = 1; // vorwaerts

volatile uint8_t paketpos = 0;
volatile uint8_t paketmax = 2 * ANZLOKS;

volatile uint8_t commandpos = 0; // pos im command
volatile uint8_t bytepos = 0;    // pos im Ablauf

uint16_t tritarray[] = {LO, OPEN, HI};

int achse0_startwert = 0;
uint8_t asciicounter = 0;

volatile uint8_t weichebyte6 = 0; // letztes Adressbit
volatile uint8_t weichebyte7 = 0;
volatile uint8_t weichenstatus = 0;
volatile uint16_t weichencounter = 0;
volatile uint8_t tastencounter = 0;

volatile uint8_t loopstatus = 0;
volatile uint8_t loopcounter = 0;
volatile uint8_t sourcestatus = 1; // local/USB
uint8_t oldsourcestatus = 1;
#define LOCAL 0
#define USB 1

volatile uint16_t usbweichencounter = 0;
volatile uint8_t usbgeradecounter = 0;
volatile uint8_t usbablenkungcounter = 0;

uint8_t aktuelleweiche = 0xFF;

uint8_t weichenXORcounterA = 0;
uint8_t weichenXORcounterB = 0;
uint8_t weichenXORcounterC = 0;
uint8_t weichenXORcounterD = 0;

volatile uint8_t weichenbuffer[4] = {};

#define WEICHESTART 0
#define WEICHERUN 1
#define WEICHEDELAY 2
#define WEICHEREADY 3

#define WEICHEOFF 5
#define ABLENKUNG 6
#define GERADE 7
#define WEICHENIMPULSDAUER 0xAF
#define MAXWEICHENCOUNTER 50

// Hardware-Timer (Ersatz fuer Teensy IntervalTimer)
hw_timer_t *paketTimer = NULL;

// IRAM_ATTR: werden aus dem Timer-Interrupt aufgerufen
void IRAM_ATTR OSZIA_LO(void)
{
    if (TEST)
        digitalWriteFast(OSZIA_PIN, LOW);
}

void IRAM_ATTR OSZIA_HI(void)
{
    if (TEST)
        digitalWriteFast(OSZIA_PIN, HIGH);
}

void IRAM_ATTR OSZIA_TOGG(void)
{
    if (TEST)
        digitalToggleFast(OSZIA_PIN);
}

void IRAM_ATTR OSZIB_LO(void)
{
    if (TEST)
        digitalWriteFast(OSZIB_PIN, LOW);
}

void IRAM_ATTR OSZIB_HI(void)
{
    if (TEST)
        digitalWriteFast(OSZIB_PIN, HIGH);
}

void IRAM_ATTR OSZI_B_TOGG(void)
{
    if (TEST)
        digitalToggleFast(OSZIB_PIN);
}

// Timer-ISR, alle timerintervall µs
void IRAM_ATTR pakettimerfunction(void)
{
    // counter++;
    /*
  commands
  LO     0x0202  // 0000001000000010
  OPEN   0x02FE  // 0000001011111110
  HI     0xFEFE  // 1111111011111110
  */
    uint16_t aktualcommand = (paketpos < ANZLOKS) ? taskarray[paketpos][bytepos] : 0; // zu schickendes command, 16 bit; während Pause (paketpos >= ANZLOKS) keinen OOB-Read
    if ((bytepos) == 0)
    {
        // errcounter++; // 140
        if (paketpos == 0) // syncsignal
        {
            // errcounter++; // 20
            looptask = IMPULSTASK;
            // OSZI_A_LO(); // sync
            // OSZI_B_HI();
            //  weichenXORcounterD = 0;
        }

        if ((paketpos == 1))
        {
            // OSZI_B_LO();
        }

        if (paketpos == ANZLOKS) // END LOKS
        {
            looptask = PAUSETASK;
            // weichenXORcounterD = 0;
        }

        if (paketpos == ANZLOKS - 1) // Weiche
        {
            if ((taskarray[paketpos][3]) == OPEN)
            {
                OSZIA_LO();
            }

            // weichebyte6 = taskarray[paketpos][2];
            // weichebyte7 = taskarray[paketpos][3];
            // sinceweiche = 0;
            OSZIA_HI();
        }
    }
    if ((aktualcommand & (1 << commandpos)) && (paketpos < ANZLOKS)) // bit an pos commandpos: zB LO  0000001000000010
    {
        digitalWriteFast(CONTROL_PIN, HIGH);
    }
    else
    {
        digitalWriteFast(CONTROL_PIN, LOW);
    }

    if ((paketpos == 1))
    {
        // OSZI_B_LO();
    }

    if ((paketpos == ANZLOKS))
    {
        // OSZI_B_LO();
    }

    if (commandpos < 15)
    {
        commandpos++;
    }
    else
    {
        commandpos = 0;
        // OSZI_A_HI();
        bytepos++;
        if (bytepos >= 20 + paketpause) // Paket fertig
        {
            bytepos = 0;

            if (paketpos < paketmax - 1)
            {
                paketpos++;                   // jede Lok ein Paket
                if (paketpos == paketmax - 1) // Paketserie fertig
                {
                    paketpos = 0;
                    // taskarray[ANZLOKS - 1][3] = HI; // OPEN entfernen, Adresse auf 2,2,2,2 stellen
                    // taskarray[ANZLOKS - 1][15] = HI;
                    // OSZI_B_HI();
                }
            }
            else
            {
                // paketpos = 0;
            }
        }
    }
} // pakettimerfunction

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

void setup()
{
    pinMode(LED_PIN, OUTPUT);
    pinMode(CONTROL_PIN, OUTPUT); // noetig fuer digitalWriteFast (setzt nur das Output-Register)
    pinMode(OSZIA_PIN, OUTPUT);
    pinMode(OSZIB_PIN, OUTPUT);

    Serial.begin(115200);
    delay(1000);

    Serial.println("ESP32-S3 gestartet");

    init_analog();

    // Hardware-Timer 0: APB 80 MHz / 80 = 1 MHz -> 1 Tick = 1 µs
    paketTimer = timerBegin(0, 80, true);
    timerAttachInterrupt(paketTimer, &pakettimerfunction, true);
    timerAlarmWrite(paketTimer, timerintervall, true); // alle timerintervall µs, autoreload
    timerAlarmEnable(paketTimer);

    // Takt fuer Loks
    pinMode(LOOPLED, OUTPUT);
    /*
    // keine Lokalen Pots
    digitalWrite(POS_A_PIN, 0);
    pinMode(POS_A_PIN, OUTPUT);
    digitalWrite(POS_B_PIN, 0);
    pinMode(POS_B_PIN, OUTPUT);
    digitalWrite(POS_C_PIN, 0);
    pinMode(POS_C_PIN, OUTPUT);
    digitalWrite(POS_D_PIN, 0);
    pinMode(POS_D_PIN, OUTPUT);
    */
}

void loop()
{
    // digitalWrite(LED_PIN, HIGH);
    // Serial.print(counter);
    // Serial.println("\tLED EIN ");
    // delay(50);
    counter += 1;
    if (counter > 0xAFF)
    {
        counter = 0;
        digitalWrite(LED_PIN, !(digitalRead(LED_PIN)));
    }

    // digitalWrite(LED_PIN, LOW);
    // Serial.println("LED AUS");
    // delay(50);
}