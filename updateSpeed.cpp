#include "updateSpeed.h"

// Callback for the LVGL animation engine
static void meter_anim_cb(void * var, int32_t val) {
    // Uses the 'speed' object from screens.h
    lv_meter_set_indicator_value(objects.speed, (lv_meter_indicator_t*) var, val);
}

void update_speed_ui(int32_t current_speed, int32_t target_speed) {
    // Static pointer ensures we only find the needle once
    // lv_meter_indicator_t* speed_needle;

    // Fetch the first indicator in the list (the needle)
    // speed_needle = (lv_meter_indicator_t *)_lv_ll_get_head(objects.speed->indicator_ll);
    
    // 2. Safety check: ensure screen is loaded and needle exists
    // if (!speed_needle) return;

    // 3. Setup and start the animation
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_exec_cb(&a, meter_anim_cb);
    lv_anim_set_var(&a, indicator1);
    
    // Animate from current needle position to target
    lv_anim_set_values(&a, current_speed, target_speed);
    
    lv_anim_set_time(&a, 300); // 300ms for a responsive feel
    
    lv_anim_start(&a);
}