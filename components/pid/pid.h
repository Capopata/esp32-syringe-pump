#pragma once

#include "esp_timer.h"
#include "motor.h"
#include "encoder.h"
#include "system_state.h"

#define CONTROL_PERIOD_MS   10
#define ENCODER_PPR         2632.0f
#define LEAD_SCREW_MM      0.5f
#define CYLINDER_D_MM      4.6f
#define GEAR_RATIO         94.0f

#define PISTON_AREA_MM2    (3.1415926f * CYLINDER_D_MM * CYLINDER_D_MM / 4.0f)
#define VOL_PER_REV_UL     (PISTON_AREA_MM2 * LEAD_SCREW_MM)
#define FLOW_TO_PWM 0.95f

extern float i_limit ;

// ===== PID PARAMETERS =====
static float Kp = 8.5f;
static float Ki = 1.0f;
static float Kd = 0.05f;

static float target_flowrate = 20.0f;
static float target_volume = 200.0f;

// ===== Controller States =====
static float r_position = 0;     // reference position(pulse)
static float integral = 0;
static float last_error = 0;

// ===== FEEDFORWARD PARAMETERS =====
//static float Kv =  3.6f;   // duty per RPM 
//static float Kf = 170.0f;   // bù ma sát (offset)
static const char *TAG = "PID_CTRL";

extern QueueHandle_t log_queue;

void control_task(void *arg);
void log_task(void *arg);

float flow_from_pulse(int32_t delta_pulse, float dt_sec);
float flow_from_pulse(int32_t delta_pulse, float dt_sec);