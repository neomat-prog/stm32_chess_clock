/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : chess_clock.c
 * @brief          : Chess clock logic implementation
 ******************************************************************************
 */
/* USER CODE END Header */

#include "chess_clock.h"
#include "lcd.h"

/* Private helper functions */
static void display_timer(uint8_t minutes, uint8_t seconds, uint8_t col);
static void display_player_name(char *name, uint8_t col);

/**
 * @brief Initialize chess clock with starting time
 * @param state Pointer to chess clock state
 * @param minutes Starting time in minutes for each player
 */
void chess_clock_init(ChessClockState *state, uint8_t minutes)
{
  state->player1_minutes = minutes;
  state->player1_seconds = 0;
  state->player2_minutes = minutes;
  state->player2_seconds = 0;
  state->player1_finished = 0;
  state->player2_finished = 0;
  state->active_player = 1;
  state->game_started = 0;
  state->game_paused = 0;
  state->last_update = HAL_GetTick();
}

/**
 * @brief Update chess clock countdown
 * @param state Pointer to chess clock state
 */
void chess_clock_update(ChessClockState *state)
{
  uint32_t current_time = HAL_GetTick();

  // Only countdown if game is running and not paused
  if (state->game_started && !state->game_paused &&
      (current_time - state->last_update >= 1000)) {
    state->last_update = current_time;

    // Countdown the active player
    if (state->active_player == 1 && !state->player1_finished) {
      if (state->player1_seconds > 0) {
        state->player1_seconds--;
      } else if (state->player1_minutes > 0) {
        state->player1_minutes--;
        state->player1_seconds = 59;
      } else {
        state->player1_finished = 1;
        state->game_started = 0;  // Stop game
      }
      chess_clock_display(state);
    }
    else if (state->active_player == 2 && !state->player2_finished) {
      if (state->player2_seconds > 0) {
        state->player2_seconds--;
      } else if (state->player2_minutes > 0) {
        state->player2_minutes--;
        state->player2_seconds = 59;
      } else {
        state->player2_finished = 1;
        state->game_started = 0;  // Stop game
      }
      chess_clock_display(state);
    }
  }
}

/**
 * @brief Display chess clock on LCD
 * @param state Pointer to chess clock state
 */
void chess_clock_display(ChessClockState *state)
{
  lcd_clear();

  // Display Player 1
  if (!state->player1_finished) {
    display_timer(state->player1_minutes, state->player1_seconds, 0);
  } else {
    display_player_name("LOSE", 0);
  }

  // Display Player 2
  if (!state->player2_finished) {
    display_timer(state->player2_minutes, state->player2_seconds, 9);
  } else {
    display_player_name("LOSE", 9);
  }
}

/**
 * @brief Handle Player 1 button press (PA10)
 * @param state Pointer to chess clock state
 */
void chess_clock_handle_button1(ChessClockState *state)
{
  if (!state->game_started) {
    // First move - start the game with Player 1
    state->game_started = 1;
    state->active_player = 1;
    state->game_paused = 0;
    state->last_update = HAL_GetTick();
  }
  else if (state->active_player == 1 && !state->game_paused &&
           !state->player1_finished && !state->player2_finished) {
    // Switch to Player 2
    state->active_player = 2;
    state->last_update = HAL_GetTick();
    chess_clock_display(state);
  }
}

/**
 * @brief Handle Player 2 button press (PA9)
 * @param state Pointer to chess clock state
 */
void chess_clock_handle_button2(ChessClockState *state)
{
  if (state->active_player == 2 && state->game_started && !state->game_paused &&
      !state->player1_finished && !state->player2_finished) {
    // Switch to Player 1
    state->active_player = 1;
    state->last_update = HAL_GetTick();
    chess_clock_display(state);
  }
}

/**
 * @brief Handle pause button press (PA8)
 * @param state Pointer to chess clock state
 */
void chess_clock_handle_pause(ChessClockState *state)
{
  if (state->game_started) {
    state->game_paused = !state->game_paused;

    // If unpausing, reset timer to avoid time jump
    if (!state->game_paused) {
      state->last_update = HAL_GetTick();
    }

    chess_clock_display(state);
  }
}

/**
 * @brief Display timer in MM:SS format
 * @param minutes Minutes to display
 * @param seconds Seconds to display
 * @param col Column position on LCD
 */
static void display_timer(uint8_t minutes, uint8_t seconds, uint8_t col)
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

/**
 * @brief Display player name/status
 * @param name String to display
 * @param col Column position on LCD
 */
static void display_player_name(char *name, uint8_t col)
{
  lcd_set_cursor(0, col);
  lcd_print(name);
}
