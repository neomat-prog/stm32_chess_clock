/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : button.c
 * @brief          : Button handler with debouncing implementation
 ******************************************************************************
 */
/* USER CODE END Header */

#include "button.h"

/**
 * @brief Initialize button structure
 * @param btn Pointer to button structure
 * @param port GPIO port
 * @param pin GPIO pin
 * @param debounce_ms Debounce delay in milliseconds
 */
void button_init(Button *btn, GPIO_TypeDef *port, uint16_t pin, uint32_t debounce_ms)
{
  btn->port = port;
  btn->pin = pin;
  btn->last_state = 0;
  btn->debounce_delay = debounce_ms;
}

/**
 * @brief Check if button is pressed (with debouncing)
 * @param btn Pointer to button structure
 * @return 1 if button was just pressed, 0 otherwise
 */
uint8_t button_is_pressed(Button *btn)
{
  uint8_t current_state = HAL_GPIO_ReadPin(btn->port, btn->pin);

  // Button pressed (active low with pull-up)
  if (current_state == GPIO_PIN_RESET && btn->last_state == 0) {
    btn->last_state = 1;
    HAL_Delay(btn->debounce_delay);
    return 1;
  }
  // Button released
  else if (current_state == GPIO_PIN_SET) {
    btn->last_state = 0;
  }

  return 0;
}
