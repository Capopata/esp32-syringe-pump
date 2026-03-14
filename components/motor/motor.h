#pragma once

#include <stdint.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "esp_err.h"
#include "esp_log.h"
#include "driver/gpio.h"


#define MOTOR_IN1_PIN       18
#define MOTOR_IN2_PIN       19
#define MOTOR_SLP_PIN       0

#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define LEDC_OUTPUT_IO_IN1      MOTOR_IN1_PIN
#define LEDC_OUTPUT_IO_IN2      MOTOR_IN2_PIN
#define LEDC_CHANNEL_IN1        LEDC_CHANNEL_0
#define LEDC_CHANNEL_IN2        LEDC_CHANNEL_1
#define LEDC_DUTY_RES           LEDC_TIMER_10_BIT // Set duty resolution to 13 bits
#define LEDC_DUTY               (300) // Set duty to 60%
#define LEDC_FREQUENCY          (5000) // Frequency in Hertz. Set frequency at 4 kHz

#define MAX_DUTY                 1023

void motor_ledc_init(void);

void motor_set_pwm(int pwm);

void motor_stop(void);