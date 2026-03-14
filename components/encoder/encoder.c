#include "encoder.h"
#include "motor.h"
#include "freertos/FreeRTOS.h"
#include "soc/gpio_struct.h"
#include "freertos/task.h"
#include "esp_attr.h"
#include "esp_log.h"

static const char *TAG = "ENCODER";

// volitile: báo cho trình biên dịch biết biến này có thể thay đổi bất ngờ bởi ngắt
static volatile int64_t pulse_count = 0;

// Biến lưu xung lần trước để tính rpm
static int64_t last_pulse_count = 0;

static int8_t encoder_table[16] = {
        0, -1,  1,  0,
        1,  0,  0, -1,
        -1,  0,  0,  1,
        0,  1, -1,  0
};

//Khóa an toàn để bảo toàn biến pulse_count khi dùng đa lõi
static portMUX_TYPE spinlock = portMUX_INITIALIZER_UNLOCKED;

//Hàm ngắt
static void IRAM_ATTR encoder_isr_handler(void *arg){

    static uint8_t last = 0;

    //Cấm các ngắt khác xen vào
    portENTER_CRITICAL_ISR(&spinlock);

    uint32_t gpio_raw = GPIO.in.val; 
    uint8_t current = ((gpio_raw >> ENCODER_A_PIN) & 0x1) << 1 | 
                  ((gpio_raw >> ENCODER_B_PIN) & 0x1);
    uint8_t index = (last << 2)|current;

    pulse_count += encoder_table[index];    
    last = current;

    // Thoát vùng an toàn
    portEXIT_CRITICAL_ISR(&spinlock);
}

void encoder_init(void){
    gpio_config_t io_conf = {
        // Ngắt ở cả cạnh Lên và Xuống (Any Edge) để tăng độ mịn gấp đôi
        .intr_type = GPIO_INTR_ANYEDGE, 
        .pin_bit_mask = (1ULL << ENCODER_A_PIN) | (1ULL << ENCODER_B_PIN),
        .mode = GPIO_MODE_INPUT,
        // Cảm biến Hall N20 thường là Open-Drain, PHẢI KÉO LÊN (Pull-up)
        .pull_up_en = GPIO_PULLUP_ENABLE, 
        .pull_down_en = GPIO_PULLDOWN_DISABLE
    };
    gpio_config(&io_conf);

    gpio_install_isr_service(ESP_INTR_FLAG_IRAM | ESP_INTR_FLAG_LEVEL3);

    // Gán hàm xử lý ngắt cho chân A 
    gpio_isr_handler_add(ENCODER_A_PIN, encoder_isr_handler, NULL);
    gpio_isr_handler_add(ENCODER_B_PIN, encoder_isr_handler, NULL);

    ESP_LOGI(TAG, "Encoder initialized!");
}

int64_t encoder_get_counter(void){
    int64_t count;
    portENTER_CRITICAL(&spinlock);
    count = pulse_count;
    portEXIT_CRITICAL(&spinlock);
    return count;
}
void encoder_reset(void){
    portENTER_CRITICAL(&spinlock);
    pulse_count = 0;
    last_pulse_count = 0;
    portEXIT_CRITICAL(&spinlock);
}
float encoder_calculate_rpm(uint32_t dt_ms){
    int64_t current_count = encoder_get_counter();
    
    int64_t delta_pulses = current_count - last_pulse_count;
    last_pulse_count = current_count;

    float rpm = ((float)delta_pulses / ENCODER_PPR) * (60000.0f / dt_ms);

    return rpm;
}
