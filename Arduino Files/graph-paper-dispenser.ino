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
const byte AUTH_UIDS[NUM_CARDS][4] = {}; // UIDs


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


// OLED Setup

MFRC522 rfid(RFID_SS, RFID_RST);
U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

const int LOG_LINES = 5;
char logBuf[LOG_LINES][22];
volatile byte credits = 0;

void drawScreen() {
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x10_tf);
  char head[24];
  snprintf(head, sizeof(head), "GRAPH PAPER  Cr:%d", credits);
  oled.drawStr(0, 9, head);
  oled.drawHLine(0, 11, 128);
  for (int i = 0; i < LOG_LINES; i++) oled.drawStr(0, 23 + i * 10, logBuf[i]);
  oled.sendBuffer();
}

void logMsg(const char *msg) {
  for (int i = 0; i < LOG_LINES - 1; i++) strcpy(logBuf[i], logBuf[i + 1]);
  strncpy(logBuf[LOG_LINES - 1], msg, 21);
  logBuf[LOG_LINES - 1][21] = '\0';
  Serial.println(msg);
  drawScreen();
}

void logSteps(const char *label, long n) {
  char b[22];
  snprintf(b, sizeof(b), "%s %ld", label, n);
  logMsg(b);
}


// Stepper Motor Driver Setup

void stepOnce() {
  digitalWrite(STEP_PIN, HIGH);
  delayMicroseconds(STEP_PULSE_US);
  digitalWrite(STEP_PIN, LOW);
  delayMicroseconds(STEP_GAP_US);
}

void motorOn()  { digitalWrite(DIR_PIN, DIR_FWD); digitalWrite(EN_PIN, LOW); }
void motorOff() { digitalWrite(EN_PIN, HIGH); }

bool pageAtExit() {
  bool v = digitalRead(IR_PIN);
  return IR_ACTIVE_LOW ? (v == LOW) : (v == HIGH);
}

enum State { IDLE, WAIT_ENTRY, WAIT_EXIT, PUSH_OUT };
State state = IDLE;
long steps = 0;

void startDispense(const char *source) {
  logMsg(source);
  steps = 0;
  motorOn();
  logMsg("Feeding page...");
  state = WAIT_ENTRY;
}


// Setup Function

void setup() {
  Serial.begin(9600);
  pinMode(COIN_PIN, INPUT_PULLUP);
  pinMode(IR_PIN, INPUT);
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(EN_PIN, OUTPUT);
  motorOff();

  oled.begin();
  SPI.begin();
  rfid.PCD_Init();
  attachInterrupt(digitalPinToInterrupt(COIN_PIN), coinISR, FALLING);

  for (int i = 0; i < LOG_LINES; i++) logBuf[i][0] = '\0';
  logMsg("System ready");
  logMsg("Coin or tap card");
}


// Loop Function

void loop() {
  switch (state) {

    case IDLE:
      if (credits > 0) {
        noInterrupts(); credits--; interrupts();
        startDispense("Coin detected");
      } else if (facultyTapped()) {
        lastCardServedMs = millis();
        startDispense("Faculty card OK");
      }
      break;

    case WAIT_ENTRY:
    stepOnce();
      steps++;
      if (pageAtExit()) {
        logSteps("Page entry @", steps);
        steps = 0;
        state = WAIT_EXIT;
      }
      break;

    case WAIT_EXIT:
    stepOnce();
      steps++;
      if (!pageAtExit()) {
        logSteps("Page length", steps);
        state = PUSH_OUT;
      }
      break;

    case PUSH_OUT:
      for (int i = 0; i < EXTRA_STEPS; i++) stepOnce();
      motorOff();
      logMsg("Page dispensed");
      logMsg("Coin or tap card");
      state = IDLE;
      break;
  }
}