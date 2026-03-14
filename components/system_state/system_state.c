#include "system_state.h"

system_state_t g_system_state = {
    .runTime = 0.0f,
    .timeRun = 0.0f,
    .flow_setpoint = 1.0f,
    .flow_actual = 0.0f,
    .volume_target = 300.0f,
    .volume_infused = 0.0f,
    .ref_poisition = 0.0f,
    .actual_poisition =0.0f, 

    .run_state = sys_stop,
    .ui_state = ui_menu,
    .control_mode = ctrl_PID,
};

void system_task(void *arg){
    system_state_t *g_system_state = (system_state_t *)arg;
    system_event_t ev;

    while(1)
    {
        if(xQueueReceive(g_change_sys, &ev, portMAX_DELAY))
        {
            switch(ev)
            {
                case EVENT_RUN_TOGGLE:

                    if(g_system_state->run_state == sys_stop)
                    {    g_system_state->run_state = sys_run;
                        printf("SYSTEM RUN\n");
                    
                    }else if(g_system_state->run_state == sys_run){
                        
                        g_system_state->run_state = sys_pause;
                        printf("SYSTEM PAUSE\n");
                    
                    }else{
                        g_system_state->run_state = sys_stop;
                        printf("SYSTEM STOP\n");
                    }

                    break;

                case EVENT_FLOW_INC:
                    if(g_system_state->run_state == sys_stop)
                    {
                        g_system_state->flow_setpoint += 1;
                        printf("Increase flowrate: %.2f\n", g_system_state->flow_setpoint);
                    }else if(g_system_state->run_state== sys_pause){
                        g_system_state->run_state = sys_withdraw;
                    }

                    break;

                case EVENT_FLOW_DEC:
                    if( g_system_state->run_state == sys_stop)
                    {
                        g_system_state->flow_setpoint -= 1;
                        printf("Decrease flowrate: %.2f\n", g_system_state->flow_setpoint);
                    }else if(g_system_state->run_state == sys_pause)
                    {
                        g_system_state->run_state = sys_run;
                        printf("SYSTEM RUN CONTINUE\n");
                    }
                    break;
            }
        }
    }
}

