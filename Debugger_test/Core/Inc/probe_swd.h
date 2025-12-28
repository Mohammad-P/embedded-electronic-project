#ifndef PROBE_SWD_H
#define PROBE_SWD_H

#include "stm32f1xx_hal.h"

// Probe -> Target SWD mapping (GPIO-based)
#define PROBE_TGT_SWCLK_PORT   GPIOB
#define PROBE_TGT_SWCLK_PIN    GPIO_PIN_13

#define PROBE_TGT_SWDIO_PORT   GPIOB
#define PROBE_TGT_SWDIO_PIN    GPIO_PIN_14

#define PROBE_TGT_NRST_PORT    GPIOB
#define PROBE_TGT_NRST_PIN     GPIO_PIN_12

void PROBE_SWD_InitPins(void);          // call once after MX_GPIO_Init()
void PROBE_TargetResetPulse(void);

// Low-level SWD primitives (used by SWD engine / CMSIS-DAP glue)
void PROBE_SWDIO_Out(void);
void PROBE_SWDIO_In(void);

void PROBE_SWCLK_Write(uint8_t v);
void PROBE_SWDIO_Write(uint8_t v);
uint8_t PROBE_SWDIO_Read(void);

#endif
