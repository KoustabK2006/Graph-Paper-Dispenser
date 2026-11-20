#include <SPI.h>
#include <Wire.h>
#include <MFRC522.h>
#include <U8g2lib.h>
#include <Stepper.h>

const int COIN_PIN = 2;
const int IR_PIN   = 3;
const int STEP_PIN = 4;
const int DIR_PIN  = 5;
const int EN_PIN   = 6;
const int RFID_RST = 9;
const int RFID_SS  = 10;

// OLED: SDA/SCL on the dedicated I2C header (A4/A5)

// Faculty UIDs 
const byte NUM_CARDS = 0; // Number of UIDs registered
const byte AUTH_UIDS[NUM_CARDS][4] = {};



const bool IR_ACTIVE_LOW = true;
const int  DIR_FWD = HIGH;
const unsigned int STEP_PULSE_US = 10;
const unsigned int STEP_GAP_US   = 1500;
const long MAX_FEED_STEPS = 6000;
const int  EXTRA_STEPS = 300;
const int  MAX_RETRIES = 1;
const unsigned long DEBOUNCE_MS = 50;
const unsigned long RFID_POLL_MS = 100;
const unsigned long CARD_LOCKOUT_MS = 2000;
const unsigned long ERROR_HOLD_MS = 5000;

// Coin Detection Setup

volatile unsigned long lastCoinMs = 0;
void coinISR() {
  unsigned long now = millis();
  if (now - lastCoinMs > DEBOUNCE_MS) {
    credits++;
    lastCoinMs = now;
  }
}