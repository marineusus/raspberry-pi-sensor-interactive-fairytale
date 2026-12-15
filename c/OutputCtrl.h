#include <stdint.h>
#include <stdbool.h>

#ifndef __OUTPUTCTRL_H__
#define __OUTPUTCTRL_H__

/* I/O PIN Definitions */
// Control Pins
enum {
    OUT_CTRL_SEL0       = 5,
    OUT_CTRL_SEL1       = 13,
    OUT_CTRL_SEL_EN     = 7,
};

// Data Pins
enum {
    OUT_DATA_PIN0       = 4,
    OUT_DATA_PIN1       = 17,
    OUT_DATA_PIN2       = 18,
    OUT_DATA_PIN3       = 27,
    OUT_DATA_PIN4       = 23,
    OUT_DATA_PIN5       = 22,
    OUT_DATA_PIN6       = 24,
    OUT_DATA_PIN7       = 25,
};

/* Write Pin Output Definitions */
enum {
    OC_PIN_LED0       = 0x00,
    OC_PIN_LED1       = 0x01,
    OC_PIN_LED2       = 0x02,
    OC_PIN_LED3       = 0x03,
    OC_PIN_LED4       = 0x04,
    OC_PIN_LED5       = 0x05,
    OC_PIN_LED6       = 0x06,
    OC_PIN_LED7       = 0x07,

    OC_PIN_EXTLED0    = 0x10,
    OC_PIN_EXTLED1    = 0x11,
    OC_PIN_EXTLED2    = 0x12,
    OC_PIN_STEP_DIR   = 0x13,
    OC_PIN_STEP_EN    = 0x14,
    OC_PIN_TFT_BL     = 0x15,
    OC_PIN_TFT_RST    = 0x16,
    OC_PIN_TFT_CD     = 0x17,

    OC_PIN_IN_SEL0     = 0x20,
    OC_PIN_IN_SEL1     = 0x21,
    OC_PIN_KEY_SEL0    = 0x22,
    OC_PIN_KEY_SEL1    = 0x23,
    OC_PIN_KEY_SEL2    = 0x24,
    OC_PIN_IO_SEL0     = 0x25,
    OC_PIN_IO_SEL1     = 0x26,
    OC_PIN_BUZZ_ACT    = 0x27,

    OC_PIN_EXTOUT0    = 0x30,
    OC_PIN_EXTOUT1    = 0x31,
    OC_PIN_EXTOUT2    = 0x32,
    OC_PIN_EXTOUT3    = 0x33,
    OC_PIN_EXTOUT4    = 0x34,
    OC_PIN_EXTOUT5    = 0x35,
    OC_PIN_EXTOUT6    = 0x36,
    OC_PIN_EXTOUT7    = 0x37,
};

void OC_Init(void);
void OC_SelectGroup(unsigned char sel);
void OC_WritePin(unsigned char pin, bool state);

void OC_SelectInput(unsigned char sel);
void OC_SelectKey(unsigned char sel);
void OC_SelectIO(unsigned char sel);

void OC_WriteLED(unsigned char data);


#endif // __OUTPUTCTRL_H__
