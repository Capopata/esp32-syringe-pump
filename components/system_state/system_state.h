#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include <stdbool.h>
#include <stdint.h>
#include "button.h"

typedef enum{
    EVENT_RUN_TOGGLE,
    EVENT_FLOW_INC,
    EVENT_FLOW_DEC
} system_event_t;

typedef enum{
    sys_stop = 0,
    sys_pause,
    sys_run,
    sys_withdraw
} system_run_state_t;

typedef enum{
    ui_running = 0,
    ui_menu,
}ui_state_t;

typedef enum {
    ctrl_open = 0,
    ctrl_PID,
}control_mode_t;

typedef struct {
    /*-----Operating parameter-----*/
    float runTime;
    float timeRun;
    float flow_setpoint; // uL/min
    float flow_actual; //uL/min
    float volume_target; // uL
    float volume_infused; // uL
    float ref_poisition;
    float actual_poisition;

    /*---- System state ----*/
    system_run_state_t run_state;
    ui_state_t ui_state;
    control_mode_t control_mode;

} system_state_t;

extern system_state_t g_system_state;
void system_task(void *arg);


#endif