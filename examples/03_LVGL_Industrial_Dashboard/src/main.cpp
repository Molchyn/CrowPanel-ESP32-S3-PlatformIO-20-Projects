#include <Arduino.h>
#include <lvgl.h>
#include "LGFX_CrowPanel_70.hpp"

LGFX_CrowPanel lcd;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf1;
lv_obj_t *arc_gauge, *lbl_val;

void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    lcd.startWrite();
    lcd.setAddrWindow(area->x1, area->y1, w, h);
    lcd.writePixels((lgfx::rgb565_t *)&color_p->full, w * h);
    lcd.endWrite();
    lv_disp_flush_ready(disp);
}

void my_touch_read(lv_indev_drv_t *indev, lv_indev_data_t *data) {
    uint16_t x, y;
    if (lcd.getTouch(&x, &y)) { data->state = LV_INDEV_STATE_PR; data->point.x = x; data->point.y = y; }
    else { data->state = LV_INDEV_STATE_REL; }
}

static void slider_cb(lv_event_t *e) {
    int32_t val = lv_slider_get_value(lv_event_get_target(e));
    lcd.setBrightness(map(val, 0, 100, 15, 255));
    lv_arc_set_value(arc_gauge, val);
    lv_label_set_text_fmt(lbl_val, "%d%%", (int)val);
}

void setup() {
    lcd.init(); lcd.setBrightness(200);
    lv_init();
    buf1 = (lv_color_t *)heap_caps_malloc(800 * 60 * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
    lv_disp_draw_buf_init(&draw_buf, buf1, NULL, 800 * 60);

    static lv_disp_drv_t disp_drv; lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = 800; disp_drv.ver_res = 480;
    disp_drv.flush_cb = my_disp_flush; disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    static lv_indev_drv_t indev_drv; lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER; indev_drv.read_cb = my_touch_read;
    lv_indev_drv_register(&indev_drv);

    arc_gauge = lv_arc_create(lv_scr_act());
    lv_obj_set_size(arc_gauge, 220, 220); lv_obj_align(arc_gauge, LV_ALIGN_CENTER, -140, 0);
    lv_arc_set_range(arc_gauge, 0, 100); lv_arc_set_value(arc_gauge, 80);

    lbl_val = lv_label_create(arc_gauge);
    lv_label_set_text(lbl_val, "80%"); lv_obj_center(lbl_val);

    lv_obj_t *slider = lv_slider_create(lv_scr_act());
    lv_obj_set_width(slider, 260); lv_obj_align(slider, LV_ALIGN_CENTER, 150, 0);
    lv_slider_set_value(slider, 80, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider, slider_cb, LV_EVENT_VALUE_CHANGED, NULL);
}

void loop() { lv_timer_handler(); delay(5); }
