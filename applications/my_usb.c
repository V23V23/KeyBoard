/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-05-21     32902       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <main.h>

static rt_device_t hid_dev = RT_NULL;

rt_uint8_t report[8] = {0};

void hid_thread_entry(void *parameter)
{
    while (hid_dev == RT_NULL) {
        hid_dev = rt_device_find("hidd");
        rt_thread_mdelay(100);
    }

    rt_device_open(hid_dev, RT_DEVICE_FLAG_RDWR);

    while (1) {
        rt_device_write(hid_dev, HID_REPORT_ID_KEYBOARD1, report, 8);
        rt_thread_mdelay(8);
    }
}

int usb_kbd(void)
{
    rt_thread_t hid_thread = rt_thread_create("myhid", hid_thread_entry,
                                              RT_NULL, 512, 1, 10);
    if (hid_thread != RT_NULL) {
        rt_thread_startup(hid_thread);
    }
    return RT_EOK;
}
INIT_DEVICE_EXPORT(usb_kbd);
