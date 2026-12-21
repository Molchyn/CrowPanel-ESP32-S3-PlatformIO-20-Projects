#include <Arduino.h>
#include <lvgl.h>
#include "LGFX_CrowPanel_70.hpp"

#define RELAY_PIN 38
LGFX_CrowPanel lcd;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf1;
lv_obj_t *status_lbl;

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

static void sw_event_cb(lv_event_t *e) {
    lv_obj_t *sw = lv_event_get_target(e);
    bool state = lv_obj_has_state(sw, LV_STATE_CHECKED);
    digitalWrite(RELAY_PIN, state ? HIGH : LOW);
    lv_label_set_text(status_lbl, state ? "RELAY: ENERGIZED (ON)" : "RELAY: OPEN (OFF)");
}

void setup() {
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
    lcd.init(); lcd.setBrightness(220);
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

    lv_obj_t *sw = lv_switch_create(lv_scr_act());
    lv_obj_set_size(sw, 140, 70); lv_obj_center(sw);
    lv_obj_add_event_cb(sw, sw_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    status_lbl = lv_label_create(lv_scr_act());
    lv_label_set_text(status_lbl, "RELAY: OPEN (OFF)");
    lv_obj_align(status_lbl, LV_ALIGN_CENTER, 0, 75);
}

void loop() { lv_timer_handler(); delay(5); }
