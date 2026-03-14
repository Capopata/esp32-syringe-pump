#ifndef UI_H
#define UI_H

#include <stdint.h>
#include <stdbool.h>
#include "system_state.h"
#include "freertos/task.h"
#include "freertos/FreeRTOS.h"

/* init UI */
void ui_init(void);

/* update screen */
void ui_update_screen(void);

/* UI FreeRTOS task */
void ui_task(void *arg);

#endif