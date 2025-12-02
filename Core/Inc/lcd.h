/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : lcd.h
 * @brief          : LCD 16x2 driver header
 ******************************************************************************
 */
/* USER CODE END Header */

#ifndef __LCD_H
#define __LCD_H

#include "main.h"

/* LCD Function Prototypes */
void lcd_init(void);
void lcd_cmd(uint8_t cmd);
void lcd_char(char c);
void lcd_print(char *s);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_clear(void);

#endif /* __LCD_H */
