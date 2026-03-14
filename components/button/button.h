#pragma once

#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "system_state.h"

// ========== TIME CONFIGURATION ==========
#define BTN_DEBOUNCE_MS      50

// ========== GPIO CONFIGURATION ==========
#define BTN_SELECT_PIN       1
#define BTN_LEFT_PIN           2
#define BTN_RIGHT_PIN         3


void button_init(void);
void button_task(void *arg);



extern QueueHandle_t g_change_sys;
extern QueueHandle_t system_event_queue;