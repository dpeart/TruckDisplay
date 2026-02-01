#include "fps.h"
#include "lvgl.h"

static lv_obj_t * fps_label = NULL;
static lv_timer_t * fps_timer = NULL;

static volatile uint32_t frame_count = 0;
static uint32_t last_fps = 0;

/* Wrap the user's flush_cb so we can count frames */
static void my_flush_cb(lv_disp_drv_t * drv, const lv_area_t * area, lv_color_t * color_p)
{
    frame_count++;   // count every rendered frame

    /* Call the original flush */
    void (*orig_flush)(lv_disp_drv_t *, const lv_area_t *, lv_color_t *) =
        (void (*)(lv_disp_drv_t *, const lv_area_t *, lv_color_t *)) drv->user_data;

    orig_flush(drv, area, color_p);
}

static void fps_timer_cb(lv_timer_t * timer)
{
    last_fps = frame_count;
    frame_count = 0;

    char buf[20];
    lv_snprintf(buf, sizeof(buf), "FPS: %u", last_fps);
    lv_label_set_text(fps_label, buf);
}

void fps_init(lv_disp_t * disp, lv_obj_t * parent)
{
    if(fps_label) return;

    /* Create label */
    fps_label = lv_label_create(parent);
    lv_obj_align(fps_label, LV_ALIGN_TOP_RIGHT, -10, 10);
    lv_label_set_text(fps_label, "FPS: --");

    /* Patch flush_cb */
    lv_disp_drv_t * drv = disp->driver;

    drv->user_data = (void *) drv->flush_cb;   // save original
    drv->flush_cb = my_flush_cb;               // replace with wrapper

    /* 1-second timer */
    fps_timer = lv_timer_create(fps_timer_cb, 1000, NULL);
}
