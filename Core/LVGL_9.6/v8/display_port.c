#include "lvgl.h"
#include "tftlcd.h"
#include "cmsis_os2.h"
#include "display_port.h"

static lv_color_t pixels[480 * 8];
static lv_disp_draw_buf_t buffer;
static lv_disp_drv_t driver;

static void flush(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *colors)
{
    uint32_t count = lv_area_get_size(area);
    LCD_Set_Window(area->x1, area->y1, area->x2, area->y2);
    while (count--) {
        LCD_WriteData_Color(colors++->full);
    }
    lv_disp_flush_ready(drv);
}

void display_port_run(void)
{
    lv_init();
    lv_disp_draw_buf_init(&buffer, pixels, NULL, sizeof(pixels) / sizeof(pixels[0]));
    lv_disp_drv_init(&driver);
    driver.hor_res = tftlcd_data.width;
    driver.ver_res = tftlcd_data.height;
    driver.flush_cb = flush;
    driver.draw_buf = &buffer;
    lv_disp_drv_register(&driver);
    lv_obj_t *label = lv_label_create(lv_scr_act());
    lv_label_set_text(label, "LVGL ready");
    lv_obj_center(label);
    uint32_t last = HAL_GetTick();
    for (;;) {
        uint32_t now = HAL_GetTick();
        lv_tick_inc(now - last);
        last = now;
        lv_timer_handler();
        osDelay(5);
    }
}
