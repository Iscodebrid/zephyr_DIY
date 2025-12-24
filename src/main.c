#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/display.h>
#include <lvgl.h>

int main(void)
{
    const struct device *display_dev;

    display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
    if (!device_is_ready(display_dev)) {
        printk("Display not ready!\n");
        return 0;
    }

    lv_obj_t *label = lv_label_create(lv_scr_act());
    lv_label_set_text(label, "Ha ni yangjie ");
    lv_obj_center(label);

    display_blanking_off(display_dev);

    printk("LVGL Hello World started\n");

    while (1) {
        lv_timer_handler();   // ★ 必须
        k_sleep(K_MSEC(10));
    }
}

