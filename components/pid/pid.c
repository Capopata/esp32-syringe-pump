#include "pid.h"

int log_counter = 0;
QueueHandle_t log_queue = NULL;
TimerHandle_t xMotorTimer;
float i_limit = 600.0f;

volatile bool is_motor_running = true; 

float volume_from_count(int32_t count) {
    return count * (VOL_PER_REV_UL / ENCODER_PPR);
}

float flow_from_pulse(int32_t delta_pulse, float dt_sec) {
    float volume = volume_from_count(delta_pulse);
    return (volume / dt_sec) * 60.0f;
}


int flow_to_pwm(float flow)
{
    return (int)(flow * FLOW_TO_PWM);
}
void control_task(void *arg) {
    system_state_t *sys = (system_state_t *)arg;
    
    TickType_t last_wake_time = xTaskGetTickCount();
    const float Ts = CONTROL_PERIOD_MS / 1000.0f;

    // --- Các biến cục bộ phục vụ tính toán ---
    float r_position = 0.0f;
    float integral   = 0.0f;
    float last_error = 0.0f;
    float time_elapsed = 0.0f; 
    int64_t y_prev = 0; 
    float pumped_volume = 0.0f;
    
    // Biến lưu trạng thái cũ để bắt sự kiện chuyển đổi (Reset logic)
    system_run_state_t last_state = sys_stop;

    ESP_LOGI(TAG, "Unified Control Task Started!");

    while (1) {
        vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(CONTROL_PERIOD_MS));

        // =========================================================
        // 1. KIỂM TRA SỰ KIỆN BẮT ĐẦU BƠM MỚI (Từ STOP -> RUN)
        // =========================================================
        if (last_state == sys_stop && sys->run_state == sys_run) {
            encoder_reset();
            r_position = 0.0f;
            integral   = 0.0f;
            last_error = 0.0f;
            time_elapsed = 0.0f;
            pumped_volume = 0.0f;
            y_prev = -encoder_get_counter(); 
            ESP_LOGI(TAG, "Starting new pump cycle...");
        }
        last_state = sys->run_state; // Cập nhật trạng thái

        // Tính toán/Cập nhật tổng thời gian chạy liên tục 
        sys->runTime = (sys->volume_target / sys->flow_setpoint) * 60.0f * 1000.0f;

        // =========================================================
        // 2. STATE MACHINE CHO ĐỘNG CƠ
        // =========================================================
        switch (sys->run_state) {
            
            case sys_stop:
            case sys_pause:
                motor_set_pwm(0);
                break;

            case sys_withdraw:
                motor_set_pwm(-1000); // Rút xi-lanh lùi về
                break;

            case sys_run: {
                // --- Đọc Encoder (Dùng chung cho cả PID và Open-loop) ---
                int64_t y = -encoder_get_counter();
                int32_t delta_pulse = y - y_prev;
                
                pumped_volume += volume_from_count(delta_pulse);
                sys->volume_infused = pumped_volume;
                sys->flow_actual = flow_from_pulse(delta_pulse, Ts);
                sys->actual_poisition = (float)y;
                y_prev = y;

                // --- Kiểm tra điều kiện Dừng (Target Reached) ---
                bool is_volume_reached = (pumped_volume >= sys->volume_target);
                bool is_time_reached = ((time_elapsed * 1000.0f) >= sys->runTime);
                
                if (is_time_reached || is_volume_reached) {
                    ESP_LOGI(TAG, "Hoan thanh! The tich: %.2f/%.2f uL, Thoi gian: %.2f/%.2f s", 
                             pumped_volume, sys->volume_target, 
                             time_elapsed, sys->runTime / 1000.0f);
                             
                    sys->run_state = sys_stop;
                    motor_set_pwm(0);
                    break; // Thoát khỏi case sys_run, sang chu kỳ sau sẽ tự vào case sys_stop
                }

                // --- CHỌN THUẬT TOÁN ĐIỀU KHIỂN ---
                if (sys->control_mode == ctrl_PID) {
                    // Thuật toán PID
                    float target_rpm = sys->flow_setpoint / VOL_PER_REV_UL;
                    float pulse_per_sec = target_rpm * ENCODER_PPR / 60.0f;
                    r_position += pulse_per_sec * Ts; 
                    sys->ref_poisition = r_position;

                    float error = r_position - (float)y;
                    
                    integral += error * Ts;
                    if (integral > i_limit)  integral = i_limit;
                    if (integral < -i_limit) integral = -i_limit;
                    
                    float derivative = (error - last_error) / Ts;
                    last_error = error;
                    
                    float u_pid = Kp * error + Ki * integral + Kd * derivative;
                    float output = u_pid;

                    if (output > MAX_DUTY)  output = MAX_DUTY;
                    if (output < -MAX_DUTY) output = -MAX_DUTY;
                    
                    motor_set_pwm((int)output);

                } else if (sys->control_mode == ctrl_open) {
                    // Thuật toán Vòng hở
                    float pwm = flow_to_pwm(sys->flow_setpoint);
                    motor_set_pwm((int)pwm);
                }

                // --- Cập nhật thời gian chung ---
                time_elapsed += Ts;
                sys->timeRun = time_elapsed;

                        // =========================================================
                // 3. DEBUG / LOGGING VÀO QUEUE
                // =========================================================
                log_counter++;
                if (log_counter >= 10) { // Chu kỳ 100ms
                    log_counter = 0;
                    // Lưu ý: Đảm bảo log_queue đã được tạo để nhận Pass-by-value như mình nhắc ở trên
                    xQueueSend(log_queue, sys, 0); 
                }
                break;
            }
        }

    }
}

void log_task(void *arg) {
    // Không cần dùng g_system_state ở đây nữa
    system_state_t snapshot_data; // Biến cục bộ để hứng dữ liệu

    ESP_LOGI(TAG, "Log task started");

    while (1) {
        // Đợi vô tận (portMAX_DELAY) cho đến khi có data trong Queue
        if (xQueueReceive(log_queue, &snapshot_data, portMAX_DELAY) == pdTRUE) {
            
            // In ra từ bản sao (snapshot_data), thay vì g_system_state
            printf("%.2f %.2f %.2f %.2f %.3f %.2f %.2f\n",
                snapshot_data.timeRun,
                snapshot_data.flow_setpoint,
                snapshot_data.flow_actual,
                snapshot_data.volume_target,
                snapshot_data.volume_infused,
                snapshot_data.ref_poisition,
                snapshot_data.actual_poisition);
        }
    }
}

