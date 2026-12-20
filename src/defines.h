//
//  text.h
//  
//
//  Created by Ruedi Heimlicher on 18.12.2026.
//
//

#ifndef DEFINES_h
#define DEFINES_h

#define TEST 1



#define HI 0xFEFE   // 1111111011111110
#define LO 0x0202   // 0000001000000010
#define OPEN 0x02FE // 0000001011111110

#define TIMERINTERVALL 24 // Zeitfenster für Serie
#define PAUSE 5           // Abstand zwischen Paketen

#define BOARD_TEENSY 2 //TEENSY
#define BOARD_6 6

#define CE_PIN 41
#define CSN_PIN 03

#define OSZIA_PIN 39
#define OSZIB_PIN 40

#define ANZLOKS 6

#define ANZLOKALLOKS 6 // anz loks bei lokalem Betrieb
#define ANZLOKALPOTS 4

#define IMPULSTASK 1
#define PAUSETASK 2




//#define BOARD BOARD_6
#define ANZEIGE_POT     1
#define ANZEIGE_TAST    0
#define ANZEIGE_CALIB   2
#define ANZEIGE_ADC     3
#define ANZEIGE_SLAVE   4
#define ANZEIGE_EEPROM  5

#define ANZEIGE_LEVEL  6
#define ANZEIGE_DATA    7

#define HOMESCREEN      0
#define MODELLSCREEN    1 // SYMPEL, TROTTLE ...
#define FUNKTIONSCREEN  2 // YAW,PITCH ...
#define AKTIONSCREEN    3 // LEVEL, EXPO ...


#define MODUSSCREEN     5

#define POT0LO 620  // Min wert vom ADC Pot 0
#define POT0HI 3400 // Max wert vom ADC Pot 0


#define POT1LO 620  // Min wert vom ADC Pot 1
#define POT1HI 3480 // Max wert vom ADC Pot 1



#define POTLO   1300
#define POTHI  2900


//Impulslaenge, ms
#define PPMLO  850  // Minwert ms fuer Impulslaenge
#define PPMHI  2150 // Maxwert ms fur Impulslaenge

// 
#define  MODELL         0
#define  SIM            1

#define SAVE            1
#define CANCEL          0
#define CHANGED         2
#define CALIB_START     3
#define CALIB_END       4
#define  CALIBRIERUNG         3


#define  NUM_CHANNELS   8;
#define  FRAME_LENGTH   40000; // 20 ms
#define  SYNC_PULSE     30;     // 300 µs


#define STARTWERT 2080 // Nullpunkt


#define EEPROM_WRITE 0
#define EEPROM_READ 1

#define EEPROMINDEX_U 0x10
#define EEPROMINDEX_O 0x20
#define EEPROMINDEX_M 0x30

#define EEPROMLEVELSETTINGS 0x40
#define EEPROMEXPOSETTINGS 0x48

#define EEPROMSLAVEINDEX_M 0x56


#define CONTROL_PIN 2


// defines for PINS
// links
#define PITCH_PIN A3 // PSB2: A6
#define YAW_PIN A2   // PCB2: A3

// rechts
#define ROLL_PIN           A1
#define THROTTLE_PIN       A0

//#define TASTATUR_PIN       A2
#define TASTE_OFF          0
#define TASTE_ON           1

#define BATT_PIN        A6

#define SLAVEDELAY      0

#include "soc/gpio_struct.h"

// Schneller Pin-Schreibzugriff direkt ueber die GPIO-Register (Ersatz fuer Teensy digitalWriteFast).
// Pin muss vorher mit pinMode(pin, OUTPUT) konfiguriert sein.
static inline __attribute__((always_inline)) void digitalWriteFast(uint8_t pin, uint8_t value)
{
    if (pin < 32) {
        if (value) GPIO.out_w1ts = (1UL << pin);
        else       GPIO.out_w1tc = (1UL << pin);
    } else {
        if (value) GPIO.out1_w1ts.val = (1UL << (pin - 32));
        else       GPIO.out1_w1tc.val = (1UL << (pin - 32));
    }
}

// Pin umschalten ohne digitalRead: liest den Zustand aus dem Output-Register.
static inline __attribute__((always_inline)) void digitalToggleFast(uint8_t pin)
{
    if (pin < 32) {
        uint32_t mask = (1UL << pin);
        if (GPIO.out & mask) GPIO.out_w1tc = mask;
        else                 GPIO.out_w1ts = mask;
    } else {
        uint32_t mask = (1UL << (pin - 32));
        if (GPIO.out1.val & mask) GPIO.out1_w1tc.val = mask;
        else                      GPIO.out1_w1ts.val = mask;
    }
}
#define arrow_width 16
#define arrow_height 16

static unsigned char pfeil_right[] = 
{
   0x00,0x02,0x06,0x0e,0x1e,0x3e,0x7e,0xfe,0xfe,0x7e,0x3e,0x1e,
   0x0e,0x06,0x02,0x00
};
static unsigned char pfeil_left[] = 
{
   0x80,0xc0,0xe0,0xf0,0xf8,0xfc,0xfe,0xff,0xfe,0xfc,0xf8,0xf0,
   0xe0,0xc0,0x80,0x00
};

// https://xbm.jazzychad.net

static unsigned char pfeil_up[] = 
{
   0x80,0x00,0xc0,0x01,0xe0,0x03,0xf0,0x07,0xf8,0x0f,0xfc,0x1f,0xfe,0x3f,0x00,0x00
};



static unsigned char pfeil_down[] = 
{
   0x00,0x00,0xfe,0x3f,0xfc,0x1f,0xf8,0x0f,0xf0,0x07,0xe0,0x03,
   0xc0,0x01,0x80,0x00
};





#define arrow_left_width 8
#define arrow_left_height 8




#endif


