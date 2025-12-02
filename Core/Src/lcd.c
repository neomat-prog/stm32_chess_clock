/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : lcd.c
 * @brief          : LCD 16x2 driver implementation (4-bit mode)
 ******************************************************************************
 */
/* USER CODE END Header */

#include "lcd.h"

/* Private function prototypes */
static void delay_us(uint32_t us);
static void lcd_pulse_enable(void);
static void lcd_send4(uint8_t data);

/**
 * @brief Microsecond delay
 */
static void delay_us(uint32_t us)
{
  volatile uint32_t count = us * (SystemCoreClock / 1000000) / 5;
  while(count--);
}

/**
 * @brief Pulse the enable pin
 */
static void lcd_pulse_enable(void)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
  delay_us(1);  // 1 microsecond high
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
  delay_us(50); // 50 microseconds low (command execution time)
}

/**
 * @brief Send 4 bits to LCD
 */
static void lcd_send4(uint8_t data)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, (data >> 0) & 1);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, (data >> 1) & 1);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, (data >> 2) & 1);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, (data >> 3) & 1);
  lcd_pulse_enable();
}

/**
 * @brief Send command to LCD
 */
void lcd_cmd(uint8_t cmd)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET); // RS = 0
  lcd_send4(cmd >> 4);
  lcd_send4(cmd & 0x0F);
  HAL_Delay(2);
}

/**
 * @brief Send character to LCD
 */
void lcd_char(char c)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET); // RS = 1
  lcd_send4(c >> 4);
  lcd_send4(c & 0x0F);
  delay_us(50); // Give LCD time to process the character
}

/**
 * @brief Initialize LCD in 4-bit mode
 */
void lcd_init(void)
{
  HAL_Delay(50); // Wait for LCD power-on (>40ms)

  // Initialization sequence for 4-bit mode
  lcd_send4(0x03);
  HAL_Delay(5);  // Wait >4.1ms
  lcd_send4(0x03);
  delay_us(150); // Wait >100us
  lcd_send4(0x03);
  delay_us(150);
  lcd_send4(0x02); // Set to 4-bit mode

  lcd_cmd(0x28); // 4-bit mode, 2 lines, 5x8 font
  lcd_cmd(0x0C); // Display ON, cursor OFF, blink OFF
  lcd_cmd(0x06); // Entry mode: increment cursor, no shift
  lcd_cmd(0x01); // Clear display
  HAL_Delay(2);  // Clear needs 1.64ms
}

/**
 * @brief Print string to LCD
 */
void lcd_print(char *s)
{
  while (*s)
    lcd_char(*s++);
}

/**
 * @brief Set cursor position
 * @param row Row number (0 or 1)
 * @param col Column number (0-15)
 */
void lcd_set_cursor(uint8_t row, uint8_t col)
{
  uint8_t address = (row == 0) ? 0x00 : 0x40;
  address += col;
  lcd_cmd(0x80 | address);
}

/**
 * @brief Clear LCD display
 */
void lcd_clear(void)
{
  lcd_cmd(0x01);
  HAL_Delay(2);
}
