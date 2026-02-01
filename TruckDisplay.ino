#define DEBUG 1
#include <debug.h>
#include "graphics.h"
#include "src/ui/ui.h"
#include "src/ui/vars.h"
#include "data.h"
#include <TruckCommon.h>
#include <Arduino.h>
// #include "fps.h"
#include "updateSpeed.h"

// --- FreeRTOS/ESP32: only keep mutex for RAW→RENDER protection ---
#include "freertos/FreeRTOS.h"
#include "freertos/portmacro.h"

portMUX_TYPE gaugeMux = portMUX_INITIALIZER_UNLOCKED;

// --- Double-buffering ---
GaugePacket gauge_render;
extern volatile GaugePacket gauge_raw;

// --- Safe copy from RAW → RENDER ---
void syncGaugeData(void)
{
    portENTER_CRITICAL(&gaugeMux);
    memcpy(&gauge_render, (const void *)&gauge_raw, sizeof(GaugePacket));
    portEXIT_CRITICAL(&gaugeMux);
}

/* ============================================================
   SETUP
   ============================================================ */

void setup()
{
    Serial.begin(115200);
    delay(200);
    Serial.println("Serial initialized");

    init_graphics();
    ui_init();

    // Optional: enable FPS overlay
    // lv_disp_t *disp = lv_disp_get_default();
    // fps_init(disp, lv_scr_act());

    // No startup sweeps (animations removed)
}

/* ============================================================
   MAIN LOOP (single-core LVGL)
   ============================================================ */

void loop()
{
    // 1) LVGL core (tick is already handled by hardware timer)
    lv_timer_handler();

    // 2) Safe snapshot of incoming data
    syncGaugeData();

    static int32_t last_displayed_speed = -1;

    // Only trigger animation if the value is actually different
    if (gauge_render.speed != last_displayed_speed) {
        update_speed_ui(last_displayed_speed, gauge_render.speed);
        last_displayed_speed = gauge_render.speed;
    }


    // 4) Debug generator
    static uint32_t lastDebug = 0;
    if (millis() - lastDebug > 350)
    {
        generateDebugData((GaugePacket *)&gauge_raw);
        lastDebug = millis();
    }

    delay(5);
}
