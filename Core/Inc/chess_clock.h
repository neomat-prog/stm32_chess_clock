/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : chess_clock.h
 * @brief          : Chess clock logic header
 ******************************************************************************
 */
/* USER CODE END Header */

#ifndef __CHESS_CLOCK_H
#define __CHESS_CLOCK_H

#include "main.h"

/* Chess Clock State Structure */
typedef struct {
  uint8_t player1_minutes;
  uint8_t player1_seconds;
  uint8_t player2_minutes;
  uint8_t player2_seconds;
  uint8_t player1_finished;
  uint8_t player2_finished;
  uint8_t active_player;         // 1 = player1, 2 = player2
  uint8_t game_started;
  uint8_t game_paused;
  uint32_t last_update;
} ChessClockState;

/* Function Prototypes */
void chess_clock_init(ChessClockState *state, uint8_t minutes);
void chess_clock_update(ChessClockState *state);
void chess_clock_display(ChessClockState *state);
void chess_clock_handle_button1(ChessClockState *state);
void chess_clock_handle_button2(ChessClockState *state);
void chess_clock_handle_pause(ChessClockState *state);

#endif /* __CHESS_CLOCK_H */
