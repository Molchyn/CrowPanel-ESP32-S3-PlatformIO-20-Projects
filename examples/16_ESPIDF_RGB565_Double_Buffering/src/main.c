#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_panel_ops.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

esp_lcd_panel_handle_t init_crowpanel_rgb_lcd(void) {
    // 1. Enable Backlight on GPIO 2
    gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT);
    gpio_set_level(GPIO_NUM_2, 1);

    // 2. Configure 16-bit RGB565 Panel & Bounce Buffers
    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_rgb_panel_config_t panel_cfg = {
        .clk_src = LCD_CLK_SRC_DEFAULT,
        .timings = {
            .pclk_hz = 15 * 1000 * 1000,
            .h_res = 800,
            .v_res = 480,
            .hsync_pulse_width = 48,
            .hsync_back_porch = 40,
            .hsync_front_porch = 40,
            .vsync_pulse_width = 31,
            .vsync_back_porch = 13,
            .vsync_front_porch = 1,
            .flags = { .pclk_active_neg = true },
        },
        .data_width = 16,
        .bits_per_pixel = 16,
        .num_fbs = 2,
        .bounce_buffer_size_px = 800 * 10,
        .psram_trans_align = 64,
        .hsync_gpio_num = 39,
        .vsync_gpio_num = 40,
        .de_gpio_num = 41,
        .pclk_gpio_num = 0,
        .disp_gpio_num = -1,
        .data_gpio_nums = { 15,7,6,5,4, 9,46,3,8,16,1, 14,21,47,48,45 },
        .flags = { .fb_in_psram = true },
    };
    ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_cfg, &panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
    return panel_handle;
}

void app_main(void) {
    init_crowpanel_rgb_lcd();
}
