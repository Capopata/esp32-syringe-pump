#include <stdio.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "pid.h"
#include "button.h"
#include "encoder.h"
#include "motor.h"
#include "system_state.h"
#include "ui.h"



void app_main(void){
    encoder_init();
    encoder_reset();
    motor_ledc_init();
    button_init();

// motor_set_pwm(-800);
   log_queue = xQueueCreate(20, sizeof(system_state_t));
   g_change_sys = xQueueCreate(10, sizeof(system_state_t));

    
    xTaskCreate(button_task,
                "button task",
                4096,
                &g_system_state,
                8,
                NULL);
    xTaskCreate(system_task,
            "system_task",
            4096,
            &g_system_state,
            9,
            NULL);
    xTaskCreate(ui_task,
                "ui task",
                4096,
                &g_system_state,
                6,
                NULL);
 
    xTaskCreate(control_task,
                "control_task",
                4096,
                &g_system_state,
                10,
                NULL);
    xTaskCreate(log_task,
            "log_task",
            4096,
            &g_system_state,
            5,      // priority thấp hơn
            NULL);

      
}
