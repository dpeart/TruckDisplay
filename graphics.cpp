#include <Arduino_GFX_Library.h>
#include <lvgl.h>
#include "displays_config.h"
#include "gt911.h"
#include "graphics.h"

// Display objects
Arduino_ESP32DSIPanel *dsipanel;
Arduino_DSI_Display *gfx;

// LVGL buffers
#define LVGL_TICK_PERIOD 5
#define DRAW_BUF_LINES 720
static lv_color_t *buf1 = nullptr;
static lv_color_t *buf2 = nullptr;
static lv_disp_draw_buf_t draw_buf;

// LVGL flush callback
void my_disp_flush(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = area->x2 - area->x1 + 1;
    uint32_t h = area->y2 - area->y1 + 1;
    gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)color_p, w, h);
    lv_disp_flush_ready(drv);
}

// LVGL tick
void lvgl_tick(void *arg) {
    lv_tick_inc(LVGL_TICK_PERIOD);
}

// Optional touch driver
static esp_lcd_touch_handle_t tp_handle = NULL;
void my_touch_read(lv_indev_drv_t *drv, lv_indev_data_t *data) {
    uint16_t x[5], y[5], strength[5];
    uint8_t count = 0;
    esp_lcd_touch_read_data(tp_handle);
    bool pressed = esp_lcd_touch_get_coordinates(tp_handle, x, y, strength, &count, 5);
    if (pressed && count > 0) {
        data->point.x = x[0];
        data->point.y = y[0];
        data->state = LV_INDEV_STATE_PRESSED;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

void init_graphics() {
    dsipanel = new Arduino_ESP32DSIPanel(
        display_cfg.hsync_pulse_width,
        display_cfg.hsync_back_porch,
        display_cfg.hsync_front_porch,
        display_cfg.vsync_pulse_width,
        display_cfg.vsync_back_porch,
        display_cfg.vsync_front_porch,
        display_cfg.prefer_speed,
        display_cfg.lane_bit_rate);

    gfx = new Arduino_DSI_Display(
        display_cfg.width,
        display_cfg.height,
        dsipanel,
        0,
        true,
        display_cfg.lcd_rst,
        display_cfg.init_cmds,
        display_cfg.init_cmds_size);

    if (!gfx->begin()) {
        Serial.println("gfx->begin() failed!");
        return;
    }

    lv_init();

    size_t buf_pixels = display_cfg.width * DRAW_BUF_LINES;
    buf1 = (lv_color_t *)heap_caps_malloc(buf_pixels * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
    buf2 = (lv_color_t *)heap_caps_malloc(buf_pixels * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, buf_pixels);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = display_cfg.width;
    disp_drv.ver_res = display_cfg.height;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_t *disp = lv_disp_drv_register(&disp_drv);

    // Optional: Touch
    DEV_I2C_Port port = DEV_I2C_Init();
    tp_handle = touch_gt911_init(port);
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touch_read;
    lv_indev_drv_register(&indev_drv);

    // LVGL tick timer
    const esp_timer_create_args_t lvgl_timer_args = {
        .callback = &lvgl_tick,
        .name = "lvgl_tick"
    };
    esp_timer_handle_t lvgl_timer;
    esp_timer_create(&lvgl_timer_args, &lvgl_timer);
    esp_timer_start_periodic(lvgl_timer, LVGL_TICK_PERIOD * 1000);

    Serial.println("Graphics/LVGL initialized");
}

void graphics_tick() {
    lv_timer_handler();
    // delay(5);
}
