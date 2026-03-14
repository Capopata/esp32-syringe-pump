#include "motor.h"

static const char *TAG = "MOTOR CONTROL";

void motor_ledc_init(void){

    ESP_LOGI(TAG, "initializing.....");
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .duty_resolution  = LEDC_DUTY_RES,
        .timer_num        = LEDC_TIMER,
        .freq_hz          = LEDC_FREQUENCY,  // Set output frequency at 5 kHz
        .clk_cfg          = LEDC_AUTO_CLK
    };

    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel_in1 = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL_IN1,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = LEDC_OUTPUT_IO_IN1,
        .duty           = 0, // Set duty to 0%
        .hpoint         = 0
    };
    
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel_in1));

    ledc_channel_config_t ledc_channel_in2 = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL_IN2,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = LEDC_OUTPUT_IO_IN2,
        .duty           = 0, // Set duty to 0%
        .hpoint         = 0
    };
    
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel_in2));

    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << MOTOR_SLP_PIN), // Chọn các chân muốn cấu hình
        .mode = GPIO_MODE_OUTPUT,            // Chế độ Output
        .pull_up_en = GPIO_PULLUP_DISABLE,   // Không kéo lên
        .pull_down_en = GPIO_PULLDOWN_ENABLE, // Không kéo xuống
        .intr_type = GPIO_INTR_DISABLE,      // Tắt ngắ
    };
    gpio_config(&io_conf);
    gpio_set_level(MOTOR_SLP_PIN, 1);
    ESP_LOGI(TAG, "MOTOR Initialized!");
}

void motor_set_pwm(int pwm)
{
    if (pwm > MAX_DUTY) pwm = MAX_DUTY;
    if (pwm < -MAX_DUTY) pwm = -MAX_DUTY;

    uint32_t duty = abs(pwm);

    if (pwm > 0) {
        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_IN1, 0);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_IN1);

        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_IN2, duty);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_IN2);
    }
    else if (pwm < 0) {
        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_IN2, 0);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_IN2);

        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_IN1, duty);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_IN1);
    }
    else {
        motor_stop();
    }
}


void motor_stop(void){
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_IN1, MAX_DUTY);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_IN1);

    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_IN2, MAX_DUTY);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_IN2);
}