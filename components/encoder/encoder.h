#pragma once

#include <stdint.h>
#include "driver/gpio.h"

#define ENCODER_A_PIN GPIO_NUM_6
#define ENCODER_B_PIN GPIO_NUM_7

#define ENCODER_PPR 2632.0f

//Hàm khởi tạo encoder
void encoder_init(void);

int64_t encoder_get_counter(void);

void encoder_reset(void);

float encoder_calculate_rpm(uint32_t dt_ms);
