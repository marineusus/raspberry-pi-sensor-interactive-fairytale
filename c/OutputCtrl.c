#include <stdio.h>
#include <stdlib.h>
#include <wiringPi.h>

#include "OutputCtrl.h"

/* Default output data */
#define OUT_GROUPA_DEFAULT    0x00      // LED All OFF
#define OUT_GROUPB_DEFAULT    0x10      // Ext.LED All OFF, Stepper Motor Disable, TFT Disable
#define OUT_GROUPC_DEFAULT    0x00      // In.SEL 00, Key.SEL 000, IO.SEL 00, Buzzer OFF
#define OUT_GROUPD_DEFAULT    0x00      // Ext.Out All OFF

static unsigned char outDataPins[8] = {
    OUT_DATA_PIN0, OUT_DATA_PIN1, OUT_DATA_PIN2, OUT_DATA_PIN3,
    OUT_DATA_PIN4, OUT_DATA_PIN5, OUT_DATA_PIN6, OUT_DATA_PIN7};

static unsigned char outDataBuffer[4] = {
    OUT_GROUPA_DEFAULT, OUT_GROUPB_DEFAULT, OUT_GROUPC_DEFAULT, OUT_GROUPD_DEFAULT};

void _outDataWrite(unsigned char data)
{
    for (int i = 0; i < 8; i++) {
        if (data & (1 << i)) {
            digitalWrite(outDataPins[i], HIGH);
        } else {
            digitalWrite(outDataPins[i], LOW);
        }
    }
}

unsigned char _outDataRead(void)
{
    unsigned char data = 0;
 
    for (int i = 0; i < 8; i++) {
        if (digitalRead(outDataPins[i]) == HIGH) {
            data |= (1 << i);
        }
    }
 
    return data;
}

void _outGroupSelect(unsigned char sel)
{
    // Set selection pins
    digitalWrite(OUT_CTRL_SEL0, (sel & 0x01) ? HIGH : LOW);
    digitalWrite(OUT_CTRL_SEL1, (sel & 0x02) ? HIGH : LOW);
}

unsigned char _outGroupRead(void)
{
    unsigned char sel = 0;

    if (digitalRead(OUT_CTRL_SEL0) == HIGH) {
        sel |= 0x01;
    }

    if (digitalRead(OUT_CTRL_SEL1) == HIGH) {
        sel |= 0x02;
    }

    return sel;
}

void _outPinsInit(void)
{
    // Initialize control pins
    pinMode(OUT_CTRL_SEL0, OUTPUT);
    pinMode(OUT_CTRL_SEL1, OUTPUT);
    pinMode(OUT_CTRL_SEL_EN, OUTPUT);

    digitalWrite(OUT_CTRL_SEL_EN, LOW);
    digitalWrite(OUT_CTRL_SEL0, LOW);
    digitalWrite(OUT_CTRL_SEL1, LOW);

    // Initialize data pins
    for (int i = 0; i < 8; i++) {
        pinMode(outDataPins[i], OUTPUT);
        digitalWrite(outDataPins[i], LOW);
    }
}

void OC_Init(void)
{
    _outPinsInit();

    // Set default output values for all groups
    for (unsigned char sel = 0; sel < 4; sel++) {
        _outGroupSelect(sel);
        _outDataWrite(outDataBuffer[sel]);

        digitalWrite(OUT_CTRL_SEL_EN, HIGH);
        delay(1);
        digitalWrite(OUT_CTRL_SEL_EN, LOW);
        delay(1);
    }

    OC_WritePin(OC_PIN_BUZZ_ACT, HIGH);
    delay(5);
    OC_WritePin(OC_PIN_BUZZ_ACT, LOW);
}

void OC_SelectGroup(unsigned char sel)
{
    unsigned char oldSel;

    digitalWrite(OUT_CTRL_SEL_EN, LOW);
    
    oldSel = _outGroupRead();
    outDataBuffer[oldSel] = _outDataRead();

    _outGroupSelect(sel);
    _outDataWrite(outDataBuffer[sel]);
    digitalWrite(OUT_CTRL_SEL_EN, HIGH);
}

void OC_WritePin(unsigned char pin, bool state)
{
    unsigned char sel = (pin & 0x30) >> 4;
    unsigned char bit = (pin & 0x07);

    OC_SelectGroup(sel);

    if (state) {
        outDataBuffer[sel] |= (1 << bit);
    } else {
        outDataBuffer[sel] &= ~(1 << bit);
    }

    _outDataWrite(outDataBuffer[sel]);
}

void OC_SelectInput(unsigned char sel)
{
    OC_SelectGroup(2);

    outDataBuffer[2] &= ~0x03; // Clear In.SEL bits
    outDataBuffer[2] |= (sel & 0x03); // Set new In.SEL bits

    _outDataWrite(outDataBuffer[2]);
}

void OC_SelectKey(unsigned char sel)
{
    OC_SelectGroup(2);

    outDataBuffer[2] &= ~0x03; // Set In.SEL bits to 00 (Input Group A)
    outDataBuffer[2] &= ~0x1C; // Clear Key.SEL bits
    outDataBuffer[2] |= ((sel & 0x07) << 2); // Set new Key.SEL bits

    _outDataWrite(outDataBuffer[2]);
}

void OC_SelectIO(unsigned char sel)
{
    OC_SelectGroup(2);

    outDataBuffer[2] &= ~0x60; // Clear IO.SEL bits
    outDataBuffer[2] |= ((sel & 0x03) << 5); // Set new IO.SEL bits

    _outDataWrite(outDataBuffer[2]);
}

void OC_WriteLED(unsigned char data)
{
    OC_SelectGroup(0);
    _outDataWrite(data);
}

