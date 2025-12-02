/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
void lcd_init(void);
void lcd_print(char *s);
void lcd_cmd(uint8_t cmd);
void lcd_char(char c);
void lcd_set_cursor(uint8_t row, uint8_t col);
void display_timer(uint8_t minutes, uint8_t seconds, uint8_t col);
void display_player_name(char *name, uint8_t col);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */
  lcd_init();

  // Initialize timers for both players (starting from 5 minutes)
  uint8_t player1_minutes = 5;
  uint8_t player1_seconds = 0;
  uint8_t player2_minutes = 5;
  uint8_t player2_seconds = 0;

  uint8_t player1_finished = 0;
  uint8_t player2_finished = 0;

  // Chess clock control variables
  uint8_t active_player = 1;  // 1 = player1's turn, 2 = player2's turn
  uint8_t game_started = 0;   // 0 = not started, 1 = game in progress
  uint8_t game_paused = 0;    // 0 = running, 1 = paused
  uint8_t button1_pressed_last = 0;  // For debouncing PA10
  uint8_t button2_pressed_last = 0;  // For debouncing PA9
  uint8_t button_stop_pressed_last = 0;  // For debouncing PA8 (stop button)
  uint32_t last_update = HAL_GetTick();  // Initialize immediately

  // Display initial timer values
  lcd_cmd(0x01);
  HAL_Delay(2);
  display_timer(player1_minutes, player1_seconds, 0);
  display_timer(player2_minutes, player2_seconds, 9);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    // Check current time
    uint32_t current_time = HAL_GetTick();

    // Countdown active player's timer if game is running and not paused
    if (game_started && !game_paused && (current_time - last_update >= 1000)) {
      last_update = current_time;

      // Countdown the active player
      if (active_player == 1 && !player1_finished) {
        if (player1_seconds > 0) {
          player1_seconds--;
        } else if (player1_minutes > 0) {
          player1_minutes--;
          player1_seconds = 59;
        } else {
          player1_finished = 1;
          game_started = 0;  // Stop game when player runs out of time
        }
      } else if (active_player == 2 && !player2_finished) {
        if (player2_seconds > 0) {
          player2_seconds--;
        } else if (player2_minutes > 0) {
          player2_minutes--;
          player2_seconds = 59;
        } else {
          player2_finished = 1;
          game_started = 0;  // Stop game when player runs out of time
        }
      }

      // Update display after countdown
      lcd_cmd(0x01);
      HAL_Delay(2);

      // Display Player 1 timer or name
      if (!player1_finished) {
        display_timer(player1_minutes, player1_seconds, 0);
      } else {
        display_player_name("LOSE", 0);
      }

      // Display Player 2 timer or name
      if (!player2_finished) {
        display_timer(player2_minutes, player2_seconds, 9);
      } else {
        display_player_name("LOSE", 9);
      }
    }

    // Check Player 1 button (PA10) - active low
    uint8_t button1_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_10);

    if (button1_state == GPIO_PIN_RESET && button1_pressed_last == 0) {
      button1_pressed_last = 1;

      // Player 1 pressed their button
      if (!game_started) {
        // First move - start the game with Player 1
        game_started = 1;
        active_player = 1;
        game_paused = 0;  // Ensure game is not paused when starting
        last_update = HAL_GetTick();
      } else if (active_player == 1 && !game_paused && !player1_finished && !player2_finished) {
        // Switch to Player 2
        active_player = 2;
        last_update = HAL_GetTick();

        // Update display immediately
        lcd_cmd(0x01);
        HAL_Delay(2);
        display_timer(player1_minutes, player1_seconds, 0);
        display_timer(player2_minutes, player2_seconds, 9);
      }

      HAL_Delay(200);  // Debounce delay
    } else if (button1_state == GPIO_PIN_SET) {
      button1_pressed_last = 0;
    }

    // Check Player 2 button (PA9) - active low
    uint8_t button2_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_9);

    if (button2_state == GPIO_PIN_RESET && button2_pressed_last == 0) {
      button2_pressed_last = 1;

      // Player 2 pressed their button
      if (active_player == 2 && game_started && !game_paused && !player1_finished && !player2_finished) {
        // Switch to Player 1
        active_player = 1;
        last_update = HAL_GetTick();

        // Update display immediately
        lcd_cmd(0x01);
        HAL_Delay(2);
        display_timer(player1_minutes, player1_seconds, 0);
        display_timer(player2_minutes, player2_seconds, 9);
      }

      HAL_Delay(200);  // Debounce delay
    } else if (button2_state == GPIO_PIN_SET) {
      button2_pressed_last = 0;
    }

    // Check Stop button (PA8) - active low - pauses/unpauses the game
    uint8_t button_stop_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8);

    if (button_stop_state == GPIO_PIN_RESET && button_stop_pressed_last == 0) {
      button_stop_pressed_last = 1;

      // Toggle pause state if game has started
      if (game_started) {
        game_paused = !game_paused;

        // If unpausing, reset the timer to avoid time jump
        if (!game_paused) {
          last_update = HAL_GetTick();
        }

        // Update display immediately
        lcd_cmd(0x01);
        HAL_Delay(2);

        if (!player1_finished) {
          display_timer(player1_minutes, player1_seconds, 0);
        } else {
          display_player_name("LOSE", 0);
        }

        if (!player2_finished) {
          display_timer(player2_minutes, player2_seconds, 9);
        } else {
          display_player_name("LOSE", 9);
        }
      }

      HAL_Delay(200);  // Debounce delay
    } else if (button_stop_state == GPIO_PIN_SET) {
      button_stop_pressed_last = 0;
    }

    HAL_Delay(10);  // Small delay to prevent CPU hogging

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_4|GPIO_PIN_5
                          |GPIO_PIN_6|GPIO_PIN_7, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA0 PA1 PA4 PA5
                           PA6 PA7 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_4|GPIO_PIN_5
                          |GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PA8 PA9 PA10 PA11 */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void delay_us(uint32_t us)
{
  volatile uint32_t count = us * (SystemCoreClock / 1000000) / 5;
  while(count--);
}

void lcd_pulse_enable()
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET);
  delay_us(1);  // 1 microsecond high
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);
  delay_us(50); // 50 microseconds low (command execution time)
}

void lcd_send4(uint8_t data)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, (data >> 0) & 1);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, (data >> 1) & 1);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, (data >> 2) & 1);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, (data >> 3) & 1);
  lcd_pulse_enable();
}

void lcd_cmd(uint8_t cmd)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET); // RS = 0
  lcd_send4(cmd >> 4);
  lcd_send4(cmd & 0x0F);
  HAL_Delay(2);
}

void lcd_char(char c)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET); // RS = 1
  lcd_send4(c >> 4);
  lcd_send4(c & 0x0F);
  delay_us(50); // Give LCD time to process the character
}

void lcd_init()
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

void lcd_print(char *s)
{
  while (*s)
    lcd_char(*s++);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
  uint8_t address = (row == 0) ? 0x00 : 0x40;
  address += col;
  lcd_cmd(0x80 | address);
}

void display_timer(uint8_t minutes, uint8_t seconds, uint8_t col)
{
  char buffer[6];
  buffer[0] = (minutes / 10) + '0';
  buffer[1] = (minutes % 10) + '0';
  buffer[2] = ':';
  buffer[3] = (seconds / 10) + '0';
  buffer[4] = (seconds % 10) + '0';
  buffer[5] = '\0';

  lcd_set_cursor(0, col);
  lcd_print(buffer);
}

void display_player_name(char *name, uint8_t col)
{
  lcd_set_cursor(0, col);
  lcd_print(name);
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
