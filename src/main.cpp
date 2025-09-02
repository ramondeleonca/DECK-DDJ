#include <Arduino.h>
#include <HardwareSerial.h>
#include <Control_Surface.h>
#include <TFT_eSPI.h>

// ! TFT DISPLAY
TFT_eSPI tft = TFT_eSPI();

// ! MIDI INTERFACE
#define MIDI_RX_PIN 16
#define MIDI_TX_PIN 17
HardwareSerial midiSerial(1);
HardwareSerialMIDI_Interface midi(midiSerial);

// ! INPUTS
// BPM Inputs
CCValue leftBpmMSB { {22, Channel_1} };
CCValue leftBpmLSB { {23, Channel_1} };

CCValue rightBpmMSB { {24, Channel_1} };
CCValue rightBpmLSB { {25, Channel_1} };

// Beat Bar
CCValue rightBeatBar { {26, Channel_1} };
CCValue leftBeatBar { {27, Channel_1} };

void setup() {
    // Start serial for debug
    Serial.begin(115200);

    // Start serial for MIDI
    midiSerial.begin(MIDI_BAUD, SERIAL_8N1, MIDI_RX_PIN, MIDI_TX_PIN);

    // Start MIDI interfaces
    MIDI_Interface::beginAll();

    // Initialize Control Surface
    Control_Surface.begin();

    // Initialize TFT
    tft.init();
    tft.setRotation(2);
}

float prevLeftBpm;
float prevRightBpm;
void loop() {
    // * Update midi interfaces
    MIDI_Interface::updateAll();

    // * Update Control Surface
    Control_Surface.loop();

    // * BPM
    float leftBpm = (float)((leftBpmMSB.getValue() << 7) | leftBpmLSB.getValue()) / 100.0;
    float rightBpm = (float)((rightBpmMSB.getValue() << 7) | rightBpmLSB.getValue()) / 100.0;

    // * Display Beat bar
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(2);
    tft.setCursor(20, 20);
    tft.printf("L: %.2f\n", leftBeatBar);
    tft.printf("R: %.2f\n", rightBeatBar);

    delay(30);
}