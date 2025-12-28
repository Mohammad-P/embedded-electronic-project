#include "probe_swd.h"

// NOTE: CubeMX already enables GPIO clocks in MX_GPIO_Init().
// This file only configures modes when we need to switch SWDIO direction.

void PROBE_SWD_InitPins(void)
{
  // Ensure safe idle states
  HAL_GPIO_WritePin(PROBE_TGT_SWCLK_PORT, PROBE_TGT_SWCLK_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(PROBE_TGT_SWDIO_PORT, PROBE_TGT_SWDIO_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(PROBE_TGT_NRST_PORT,  PROBE_TGT_NRST_PIN,  GPIO_PIN_SET);
}

void PROBE_TargetResetPulse(void)
{
  HAL_GPIO_WritePin(PROBE_TGT_NRST_PORT, PROBE_TGT_NRST_PIN, GPIO_PIN_RESET);
  HAL_Delay(20);
  HAL_GPIO_WritePin(PROBE_TGT_NRST_PORT, PROBE_TGT_NRST_PIN, GPIO_PIN_SET);
  HAL_Delay(20);
}

void PROBE_SWDIO_Out(void)
{
  GPIO_InitTypeDef g = {0};
  g.Pin   = PROBE_TGT_SWDIO_PIN;
  g.Mode  = GPIO_MODE_OUTPUT_PP;
  g.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(PROBE_TGT_SWDIO_PORT, &g);
}

void PROBE_SWDIO_In(void)
{
  GPIO_InitTypeDef g = {0};
  g.Pin  = PROBE_TGT_SWDIO_PIN;
  g.Mode = GPIO_MODE_INPUT;
  g.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(PROBE_TGT_SWDIO_PORT, &g);
}

void PROBE_SWCLK_Write(uint8_t v)
{
  HAL_GPIO_WritePin(PROBE_TGT_SWCLK_PORT, PROBE_TGT_SWCLK_PIN,
                    v ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void PROBE_SWDIO_Write(uint8_t v)
{
  HAL_GPIO_WritePin(PROBE_TGT_SWDIO_PORT, PROBE_TGT_SWDIO_PIN,
                    v ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

uint8_t PROBE_SWDIO_Read(void)
{
  return (HAL_GPIO_ReadPin(PROBE_TGT_SWDIO_PORT, PROBE_TGT_SWDIO_PIN) == GPIO_PIN_SET) ? 1u : 0u;
}
