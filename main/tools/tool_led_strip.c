#include "cJSON.h"
#include "esp_err.h"
#include "esp_log.h"
#include "led_strip.h"
#include "led_strip_rmt.h"
#include "led_strip_types.h"
#include "tools/gpio_policy.h"

#define LED_STRIP_GPIO_PIN      GPIO_NUM_13
#define LED_STRIP_LED_MAX       10
#define LED_STRIP_RMT_RES_HZ    (10 * 1000 * 1000)

static int clamp_int(int value, int min_value, int max_value);
static uint8_t scale_u8(int value, int br);

static led_strip_handle_t s_led_strip;
static bool s_ready = false;
static const char *TAG = "tool_led_strip";

esp_err_t tool_led_strip_init(void)
{
    if (!gpio_policy_pin_is_allowed(LED_STRIP_GPIO_PIN)) {
        ESP_LOGE(TAG, "LED strip GPIO %d is not allowed by GPIO policy", LED_STRIP_GPIO_PIN);
        return ESP_OK; // Do not block MimiClaw init
    }

    led_strip_config_t led_conf = {
        .strip_gpio_num = LED_STRIP_GPIO_PIN,
        .max_leds = LED_STRIP_LED_MAX,
        .led_model = LED_MODEL_WS2812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
        .flags = {
            .invert_out = false,
        },
    };

    led_strip_rmt_config_t rmt_conf = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = LED_STRIP_RMT_RES_HZ,
        .mem_block_symbols = 0,
        .flags = {
            .with_dma = false,
        },
    };

    esp_err_t err = led_strip_new_rmt_device(&led_conf, &rmt_conf, &s_led_strip);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to create LED strip device: %d", err);
        return ESP_OK; // Do not block MimiClaw init
    }

    led_strip_clear(s_led_strip);
    s_ready = true;

    ESP_LOGI(TAG, "LED strip ready, GPIO: %d, LEDs: %d", LED_STRIP_GPIO_PIN, LED_STRIP_LED_MAX);

    return ESP_OK;
}

esp_err_t tool_led_strip_control_execute(const char *input_json, char *output, size_t output_size)
{
    if (!output || output_size == 0) {
        return ESP_ERR_INVALID_ARG;
    }

    if (!s_ready || !s_led_strip) {
        snprintf(output, output_size, "Error: LED strip not initialized");
        return ESP_FAIL;
    }

    cJSON *root = cJSON_Parse(input_json);
    if (!root) {
        snprintf(output, output_size, "Error: invalid JSON input");
        return ESP_ERR_INVALID_ARG;
    }

    cJSON *action_obj = cJSON_GetObjectItem(root, "action");
    const char *action = cJSON_IsString(action_obj) ? action_obj->valuestring : "set";

    if (strcmp(action, "off") == 0) {
        led_strip_clear(s_led_strip);
        snprintf(output, output_size, "LED strip turned off");
        cJSON_Delete(root);
        return ESP_OK;
    }

    cJSON *r_obj = cJSON_GetObjectItem(root, "r");
    cJSON *g_obj = cJSON_GetObjectItem(root, "g");
    cJSON *b_obj = cJSON_GetObjectItem(root, "b");

    if (!cJSON_IsNumber(r_obj) || !cJSON_IsNumber(g_obj) || !cJSON_IsNumber(b_obj)) {
        snprintf(output, output_size, "Error: r, g, b are required integers from 0 to 255");
        cJSON_Delete(root);
        return ESP_ERR_INVALID_ARG;
    }

    int r = clamp_int(r_obj->valueint, 0, 255);
    int g = clamp_int(g_obj->valueint, 0, 255);
    int b = clamp_int(b_obj->valueint, 0, 255);

    int br = 255;
    cJSON *br_obj = cJSON_GetObjectItem(root, "brightness");
    if (cJSON_IsNumber(br_obj)) {
        br = clamp_int(br_obj->valueint, 0, 255);
    }

    int start = 0;
    int count = LED_STRIP_LED_MAX;

    cJSON *start_obj = cJSON_GetObjectItem(root, "start");
    cJSON *count_obj = cJSON_GetObjectItem(root, "count");

    if (cJSON_IsNumber(start_obj)) {
        start = clamp_int(start_obj->valueint, 0, LED_STRIP_LED_MAX - 1);
    }

    if (cJSON_IsNumber(count_obj)) {
        count = clamp_int(count_obj->valueint, 1, LED_STRIP_LED_MAX - start);
    }

    uint8_t rr = scale_u8(r, br);
    uint8_t gg = scale_u8(g, br);
    uint8_t bb = scale_u8(b, br);

    for (int i = start; i < start + count; i++) {
        esp_err_t err = led_strip_set_pixel(s_led_strip, i, rr, gg, bb);
        if (err != ESP_OK) {
            snprintf(output, output_size, "Error: failed to set pixel");
            cJSON_Delete(root);
            return err;
        }
    }

    esp_err_t err = led_strip_refresh(s_led_strip);
    if (err != ESP_OK) {
        snprintf(output, output_size, "Error: failed to refresh LED strip");
        cJSON_Delete(root);
        return err;
    }

    snprintf(output, output_size, "LED strip set to RGB(%d,%d,%d), brightness=%d, range=%d..%d", r, g, b, br, start, start + count - 1);

    cJSON_Delete(root);
    return ESP_OK;
}

esp_err_t tool_led_strip_control(uint8_t r, uint8_t g, uint8_t b)
{
    for (int i = 0; i < LED_STRIP_LED_MAX; i++) {
        led_strip_set_pixel(s_led_strip, i, r, g, b);
    }
    led_strip_refresh(s_led_strip);
    return ESP_OK;
}

static int clamp_int(int value, int min_value, int max_value)
{
    if (value < min_value) {
        return min_value;
    }

    if (value > max_value) {
        return max_value;
    }

    return value;
}

static uint8_t scale_u8(int value, int br)
{
    value = clamp_int(value, 0, 255);
    br = clamp_int(br, 0, 255);
    return (uint8_t)((value * br) / 255);
}
