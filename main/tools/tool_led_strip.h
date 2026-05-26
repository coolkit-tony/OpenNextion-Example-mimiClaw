#pragma once

#include "esp_err.h"

esp_err_t tool_led_strip_init(void);
esp_err_t tool_led_strip_control_execute(const char *input_json, char *output, size_t output_size);
esp_err_t tool_led_strip_control(uint8_t r, uint8_t g, uint8_t b);
