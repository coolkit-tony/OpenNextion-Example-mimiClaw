#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "tools/tool_led_strip.h"

#if CONFIG_HARDWARE_MODEL_ONX2432G028
#define BTN_W       160
#define BTN_H       50
#define BTN_X1      (-90)
#define BTN_X2      90
#endif

#if CONFIG_HARDWARE_MODEL_ONX3248G035
#define BTN_W       240
#define BTN_H       80
#define BTN_X1      (-130)
#define BTN_X2      130
#endif

static void btn_click_handler(lv_event_t *e);

static const char *TAG = "ui";
static const int btn_i0 = 0;
static const int btn_i1 = 1;
static const int btn_i2 = 2;

void ui_task(void *arg)
{
    if (lvgl_port_lock(0)) {

        lv_obj_t *btn_r = lv_button_create(lv_screen_active());
        lv_obj_set_style_bg_color(btn_r, lv_palette_main(LV_PALETTE_RED), LV_PART_MAIN);
        lv_obj_set_size(btn_r, BTN_W, BTN_H);
        lv_obj_align(btn_r, LV_ALIGN_CENTER, 0, BTN_X1);
        lv_obj_add_event_cb(btn_r, btn_click_handler, LV_EVENT_CLICKED, (void *)&btn_i0);

        lv_obj_t *btn_g = lv_button_create(lv_screen_active());
        lv_obj_set_style_bg_color(btn_g, lv_palette_main(LV_PALETTE_GREEN), LV_PART_MAIN);
        lv_obj_set_size(btn_g, BTN_W, BTN_H);
        lv_obj_align(btn_g, LV_ALIGN_CENTER, 0, 0);
        lv_obj_add_event_cb(btn_g, btn_click_handler, LV_EVENT_CLICKED, (void *)&btn_i1);

        lv_obj_t *btn_b = lv_button_create(lv_screen_active());
        lv_obj_set_style_bg_color(btn_b, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
        lv_obj_set_size(btn_b, BTN_W, BTN_H);
        lv_obj_align(btn_b, LV_ALIGN_CENTER, 0, BTN_X2);
        lv_obj_add_event_cb(btn_b, btn_click_handler, LV_EVENT_CLICKED, (void *)&btn_i2);

        lvgl_port_unlock();
    }

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

static void btn_click_handler(lv_event_t *e)
{
    int *pi = lv_event_get_user_data(e);
    ESP_LOGI(TAG, "Button clicked, %d", *pi);
    if (*pi == 0) {
        // Red
        tool_led_strip_control(255, 0, 0);
    } else if (*pi == 1) {
        // Green
        tool_led_strip_control(0, 255, 0);
    } else if (*pi == 2) {
        // Blue
        tool_led_strip_control(0, 0, 255);
    } else {
        ESP_LOGW(TAG, "Unknown index: %d", *pi);
    }
}
