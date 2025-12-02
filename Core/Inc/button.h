/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : button.h
 * @brief          : Button handler with debouncing
 ******************************************************************************
 */
/* USER CODE END Header */

#ifndef __BUTTON_H
#define __BUTTON_H

#include "main.h"

/* Button State Structure */
typedef struct {
  GPIO_TypeDef *port;
  uint16_t pin;
  uint8_t last_state;
  uint32_t debounce_delay;
} Button;

/* Function Prototypes */
void button_init(Button *btn, GPIO_TypeDef *port, uint16_t pin, uint32_t debounce_ms);
uint8_t button_is_pressed(Button *btn);

#endif /* __BUTTON_H */
