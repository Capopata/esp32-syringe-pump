#include "ui.h"
#include "ssd1306.h"
#include <stdio.h>

extern system_state_t g_system_state;
extern i2c_ssd1306_handle_t i2c_ssd1306;

/* pixel position */
#define LINE_STATUS_Y   0
#define LINE_SP_Y       16
#define LINE_ACT_Y      26
#define LINE_VOL_Y      36
#define LINE_TIME_Y     46

#define VALUE_X         40

/* cache old values */
static float last_sp = -1;
static float last_act = -1;
static float last_vol = -1;
static float last_time = -1;
static system_run_state_t last_state = -1;

/*----------------------------------*/

static void draw_status(void)
{
    if(last_state == g_system_state.run_state)
        return;

    last_state = g_system_state.run_state;

    const char *text = "STOP";

    if(g_system_state.run_state == sys_run)
        text = "RUN";
    else if(g_system_state.run_state == sys_pause)
        text = "PAUSE";

    i2c_ssd1306_buffer_fill_space(&i2c_ssd1306, 0, 60, LINE_STATUS_Y, LINE_STATUS_Y+8, false);
    i2c_ssd1306_buffer_text(&i2c_ssd1306, 0, LINE_STATUS_Y, text, false);
}

/*----------------------------------*/

static void draw_setpoint(void)
{
    if(last_sp == g_system_state.flow_setpoint)
        return;

    last_sp = g_system_state.flow_setpoint;

    i2c_ssd1306_buffer_fill_space(&i2c_ssd1306, VALUE_X, VALUE_X+60, LINE_SP_Y, LINE_SP_Y+8, false);

    i2c_ssd1306_buffer_float(
        &i2c_ssd1306,
        VALUE_X,
        LINE_SP_Y,
        g_system_state.flow_setpoint,
        1,
        false
    );
}

/*----------------------------------*/

static void draw_actual(void)
{
    if(last_act == g_system_state.flow_actual)
        return;

    last_act = g_system_state.flow_actual;

    i2c_ssd1306_buffer_fill_space(&i2c_ssd1306, VALUE_X, VALUE_X+60, LINE_ACT_Y, LINE_ACT_Y+8, false);

    i2c_ssd1306_buffer_float(
        &i2c_ssd1306,
        VALUE_X,
        LINE_ACT_Y,
        g_system_state.flow_actual,
        1,
        false
    );
}

/*----------------------------------*/

static void draw_volume(void)
{
    if(last_vol == g_system_state.volume_infused)
        return;

    last_vol = g_system_state.volume_infused;

    i2c_ssd1306_buffer_fill_space(&i2c_ssd1306, VALUE_X, VALUE_X+60, LINE_VOL_Y, LINE_VOL_Y+8, false);

    i2c_ssd1306_buffer_int(
        &i2c_ssd1306,
        VALUE_X,
        LINE_VOL_Y,
        g_system_state.volume_infused,
        false
    );
}

/*----------------------------------*/

static void draw_time(void)
{
    if(last_time == g_system_state.timeRun)
        return;

    last_time = g_system_state.timeRun;

    i2c_ssd1306_buffer_fill_space(&i2c_ssd1306, VALUE_X, VALUE_X+60, LINE_TIME_Y, LINE_TIME_Y+8, false);

    i2c_ssd1306_buffer_int(
        &i2c_ssd1306,
        VALUE_X,
        LINE_TIME_Y,
        g_system_state.timeRun,
        false
    );
}

/*----------------------------------*/

void ui_init(void)
{

    init_ssd1306();
    i2c_ssd1306_buffer_clear(&i2c_ssd1306);

    i2c_ssd1306_buffer_text(&i2c_ssd1306, 0, LINE_SP_Y,   "SP:", false);
    i2c_ssd1306_buffer_text(&i2c_ssd1306, 0, LINE_ACT_Y,  "ACT:", false);
    i2c_ssd1306_buffer_text(&i2c_ssd1306, 0, LINE_VOL_Y,  "VOL:", false);
    i2c_ssd1306_buffer_text(&i2c_ssd1306, 0, LINE_TIME_Y, "TIME:", false);

    ssd1306_display();
}

/*----------------------------------*/

void ui_update_screen(void)
{
    draw_status();
    draw_setpoint();
    draw_actual();
    draw_volume();
    draw_time();

    ssd1306_display();
}

/*----------------------------------*/

void ui_task(void *arg)
{
    ui_init();

    while(1)
    {
        ui_update_screen();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
