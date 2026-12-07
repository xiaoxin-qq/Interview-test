#include "display_port.h"
#include "lvgl.h"
#include "tftlcd.h"
#include "cmsis_os2.h"
#include "tim.h"
#include "battery.h"
#include <string.h>

/* HX8357D portrait, one bit per pixel. LVGL reserves two palette entries. */
enum { WIDTH = 320, HEIGHT = 480, ROW_BYTES = WIDTH / 8, PALETTE_BYTES = 8 };
static uint32_t pixels[(PALETTE_BYTES + ROW_BYTES * HEIGHT) / 4];
static uint8_t sent[HEIGHT][ROW_BYTES];
static Battery battery = {.active = OFF, .selected = OFF};

/* Checked before the first UI frame when KEY2 is held at startup. */
static bool checking_frame;
static uint32_t checked_pixels, bad_pixels;

static bool test_bar(int32_t x, int32_t y)
{
    return (x >= 23 && x < 36 && y >= 40 && y < 420)
        || (x >= 147 && x < 162 && y >= 73 && y < 389)
        || (x >= 279 && x < 296 && y >= 104 && y < 358);
}

/* Direct mode supplies the entire framebuffer even for a small dirty rectangle. */
static void flush(lv_display_t *display, const lv_area_t *area, uint8_t *data)
{
    const unsigned stride = lv_display_get_buf_active(display)->header.stride;
    for (int y = area->y1; y <= area->y2; ++y) {
        const uint8_t *row = data + PALETTE_BYTES + (unsigned)y * stride;
        for (int x = area->x1; x <= area->x2; ++x) {
            const uint8_t mask = (uint8_t)(0x80u >> (x & 7));
            int col = x >> 3;
            bool white = (row[col] & mask) != 0;
            if (checking_frame) {
                ++checked_pixels;
                if (white != test_bar(x, y)) ++bad_pixels;
            }
            if ((row[col] ^ sent[y][col]) & mask) {
                LCD_DrawFRONT_COLOR(x, y, white ? WHITE : BLACK);
                sent[y][col] ^= mask;
            }
        }
    }
    lv_display_flush_ready(display);
}

static lv_obj_t *cells[5], *fills[5], *title, *reading, *detail, *hint;

void display_key_release(unsigned key, uint32_t held, uint32_t timestamp)
{
    (void)timestamp;
    battery_key(&battery, key, held, HAL_GetTick());
}

/* Fixed-width labels stay centered when the selected mode changes. */
LV_FONT_DECLARE(panel_font);

static lv_obj_t *pill(lv_obj_t *screen, unsigned width, lv_align_t align, int y)
{
    lv_obj_t *label = lv_label_create(screen);
    lv_obj_set_width(label, width);
    lv_obj_set_style_bg_color(label, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(label, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(label, lv_color_black(), 0);
    lv_obj_set_style_text_font(label, &panel_font, 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_ver(label, 8, 0);
    lv_obj_set_style_radius(label, LV_RADIUS_CIRCLE, 0);
    lv_obj_align(label, align, 0, y);
    return label;
}

static void create_panel(void)
{
    lv_obj_t *screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_t *section = lv_label_create(screen);
    lv_obj_set_style_text_font(section, &panel_font, 0);
    lv_obj_set_style_text_color(section, lv_color_white(), 0);
    lv_label_set_text(section, "\347\224\265\346\261\240\347\212\266\346\200\201");
    lv_obj_align(section, LV_ALIGN_TOP_LEFT, 20, 20);
    title = pill(screen, 280, LV_ALIGN_TOP_MID, 55);
    reading = lv_label_create(screen);
    lv_obj_set_style_text_color(reading, lv_color_white(), 0);
    lv_obj_set_style_text_font(reading, &lv_font_montserrat_40, 0);
    lv_obj_align(reading, LV_ALIGN_CENTER, 0, -58);
    lv_obj_t *menu = lv_label_create(screen);
    lv_obj_set_style_text_font(menu, &panel_font, 0);
    lv_obj_set_style_text_color(menu, lv_color_white(), 0);
    lv_label_set_text(menu, "\346\250\241\345\274\217\351\200\211\346\213\251");
    lv_obj_align(menu, LV_ALIGN_BOTTOM_LEFT, 20, -136);
    detail = pill(screen, 280, LV_ALIGN_BOTTOM_MID, -84);
    hint = pill(screen, 272, LV_ALIGN_BOTTOM_MID, -28);
    lv_obj_set_style_text_font(hint, &panel_font, 0);
    for (unsigned i = 0; i < 5; ++i) {
        cells[i] = lv_obj_create(screen);
        lv_obj_remove_style_all(cells[i]);
        lv_obj_set_size(cells[i], 44, 56);
        lv_obj_align(cells[i], LV_ALIGN_CENTER, ((int)i - 2) * 52, 36);
        lv_obj_set_style_radius(cells[i], 10, 0);
        lv_obj_set_style_border_width(cells[i], 2, 0);
        lv_obj_set_style_border_color(cells[i], lv_color_white(), 0);
        fills[i] = lv_obj_create(cells[i]);
        lv_obj_remove_style_all(fills[i]);
        lv_obj_set_style_radius(fills[i], 7, 0);
        lv_obj_set_size(fills[i], 36, 48);
        lv_obj_align(fills[i], LV_ALIGN_BOTTOM_MID, 0, -2);
        lv_obj_set_style_bg_color(fills[i], lv_color_white(), 0);
        lv_obj_set_style_bg_opa(fills[i], LV_OPA_COVER, 0);
    }
}

static void update_panel(lv_timer_t *timer)
{
    (void)timer;
    uint32_t now = HAL_GetTick();
    battery_update(&battery, now);
    const unsigned percent = battery.percent;
    static const char *const names[MODE_COUNT] = {
        "\345\205\205\347\224\265", "\345\274\200\346\234\272\346\224\276\347\224\265", "\350\276\271\345\205\205\350\276\271\346\224\276", "\345\276\205\346\234\272", "\345\205\263\346\234\272", "\346\237\245\347\234\213"
    };
    Mode active = battery.active;
    bool charging = active == CHARGE || active == MIXED;
    bool visible = active != OFF;
    unsigned count = battery_segments(&battery);
    unsigned height = 48, brightness = 0;
    unsigned elapsed = (battery.paused ? battery.paused_at : now) - battery.mode_at;
    const char *mode = names[active];
    if (charging) {
        brightness = percent * 5;
        if (percent == 100) mode = active == MIXED ? "\350\276\271\345\205\205\350\276\271\346\224\276 \302\267 \345\267\262\346\273\241" : "\345\267\262\345\205\205\346\273\241";
    } else if (active == DISCHARGE) {
        brightness = percent * 5;
        if (percent < 20) {
            mode = percent ? "\346\224\276\347\224\265 \302\267 \347\224\265\351\207\217\344\275\216" : "\347\224\265\351\207\217\350\200\227\345\260\275";
            brightness = percent && elapsed % 1000 < 500 ? 125 : 0;
        }
    } else if (active == IDLE) {
        unsigned phase = elapsed % 3000;
        brightness = (phase < 1500 ? phase : 3000 - phase) / 3;
    }
    __HAL_TIM_SET_COMPARE(&htim14, TIM_CHANNEL_1, 500 - brightness);
    static unsigned led_accumulator;
    led_accumulator += brightness;
    bool pulse = led_accumulator >= 500;
    if (pulse) led_accumulator -= 500;
    HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin,
                      charging || (active == IDLE && pulse) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    static const char *last_mode;
    static int last_reading = -2;
    static int last_pause = -1;
    bool pause_changed = last_pause != (int)battery.paused;
    if (mode != last_mode || pause_changed) {
        lv_label_set_text_fmt(title, "%s%s", mode, battery.paused ? " \302\267 \345\267\262\346\232\202\345\201\234" : "");
        last_pause = battery.paused;
        last_mode = mode;
    }
    int value = visible ? (int)percent : -1;
    if (value != last_reading) {
        if (visible) lv_label_set_text_fmt(reading, "%u%%", percent);
        else lv_label_set_text(reading, "");
        last_reading = value;
    }
    static Mode last_selection = MODE_COUNT;
    static Mode last_active = MODE_COUNT;
    if (battery.selected != last_selection || active != last_active || pause_changed) {
        lv_label_set_text_fmt(detail, "<   %s   >", names[battery.selected]);
        const char *action = battery.selected == active ? (battery.paused ? "\347\273\247\347\273\255" : "\346\232\202\345\201\234")
                             : battery.selected == VIEW ? "\346\214\211\344\275\2170.2\347\247\222" : "\350\277\233\345\205\245";
        lv_label_set_text_fmt(hint, "K1 \344\270\212  K2 \344\270\213  K0 %s", action);
        last_active = active;
        last_selection = battery.selected;
    }
    for (unsigned i = 0; i < 5; ++i) {
        lv_obj_set_flag(cells[i], LV_OBJ_FLAG_HIDDEN, !visible);
        lv_obj_set_flag(fills[i], LV_OBJ_FLAG_HIDDEN, i >= count || !height);
        if (height && lv_obj_get_style_height(fills[i], LV_PART_MAIN) != (int)height)
            lv_obj_set_height(fills[i], height);
    }
}

static void show_display_test(lv_display_t *display)
{
    /* Same three rectangles first through FSMC alone, then through LVGL. */
    const lv_area_t bars[] = {{23,40,35,419}, {147,73,161,388}, {279,104,295,357}};
    LCD_Clear(BLACK);
    for (unsigned i = 0; i < 3; ++i)
        LCD_Fill(bars[i].x1, bars[i].y1, bars[i].x2, bars[i].y2, WHITE);
    LCD_ShowString(12, 8, 230, 20, 16, (u8 *)"1  DIRECT LCD");
    osDelay(3000);
    lv_obj_t *screen = lv_screen_active();
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
    for (unsigned i = 0; i < 3; ++i) {
        lv_obj_t *bar = lv_obj_create(screen);
        lv_obj_remove_style_all(bar);
        lv_obj_set_pos(bar, bars[i].x1, bars[i].y1);
        lv_obj_set_size(bar, lv_area_get_width(&bars[i]), lv_area_get_height(&bars[i]));
        lv_obj_set_style_bg_color(bar, lv_color_white(), 0);
        lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
    }
    lv_obj_invalidate(screen);
    LCD_Clear(BLACK);
    memset(sent, 0, sizeof(sent));
    checking_frame = true;
    lv_refr_now(display);
    checking_frame = false;
    bool ok = checked_pixels == (uint32_t)tftlcd_data.width * tftlcd_data.height && bad_pixels == 0;
    LCD_ShowString(12, 8, 275, 20, 16, (u8 *)(ok ? "2  LVGL RAM OK" : "2  LVGL RAM CHECK FAILED"));
    osDelay(5000);
    LCD_Clear(BLACK);
    memset(sent, 0, sizeof(sent));
    lv_obj_clean(screen);
    lv_obj_invalidate(screen);
}

void display_port_init(void)
{
    if (tftlcd_data.width != WIDTH || tftlcd_data.height != HEIGHT) Error_Handler();
    LCD_Clear(BLACK);
    lv_init();
    lv_tick_set_cb(HAL_GetTick);
    lv_display_t *display = lv_display_create(tftlcd_data.width, tftlcd_data.height);
    lv_display_set_color_format(display, LV_COLOR_FORMAT_I1);
    lv_display_set_buffers(display, pixels, NULL, sizeof(pixels), LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb(display, flush);
    if (HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin) == GPIO_PIN_RESET &&
        HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
        show_display_test(display);
    create_panel();
    update_panel(NULL);
    lv_timer_create(update_panel, 10, NULL);
}
