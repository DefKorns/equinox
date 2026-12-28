/*
 *  HID driver for the 8BitDo USB Wireless Adapter 2 in D-input mode
 *
 *  Reports the buttons as those of the six button Mega Drive pad and puts the
 *  D-pad on the X and Y axes, which is what the Mega Drive Mini engine reads.
 */

/*
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the Free
 * Software Foundation; either version 2 of the License, or (at your option)
 * any later version.
 */

#include <linux/device.h>
#include <linux/hid.h>
#include <linux/module.h>
#include <linux/input.h>

#include "hid-ids.h"

#define EIGHTBITDO_REPORT_ID	1
#define EIGHTBITDO_REPORT_SIZE	10
#define EIGHTBITDO_HAT		3
#define EIGHTBITDO_AXIS_X	4
#define EIGHTBITDO_AXIS_Y	5
#define EIGHTBITDO_HAT_MASK	0x0f
#define EIGHTBITDO_HAT_COUNT	8

static int sega_buttons = 1;
module_param(sega_buttons, int, 0644);
MODULE_PARM_DESC(sega_buttons, "1 reports the buttons as those of the six-button Mega Drive pad (south A, east B, west C, north X, L1 Y, R1 Z, Options Start, PS button Mode) and the D-pad also as the left stick; read when the adapter is plugged in");

static int dpad_as_stick = 1;
module_param(dpad_as_stick, int, 0644);
MODULE_PARM_DESC(dpad_as_stick, "1 also reports the D-pad as the left stick (X and Y), 0 reports it only as a hat");

static const u16 sega_button_codes[] = {
	[1] = BTN_THUMB2,
	[2] = BTN_THUMB,
	[4] = BTN_PINKIE,
	[5] = BTN_TOP,
	[7] = BTN_TRIGGER,
	[8] = BTN_TOP2,
	[12] = BTN_BASE4,
	[13] = BTN_BASE3,
};

static int eightbitdo_mapping(struct hid_device *hdev, struct hid_input *hi,
		struct hid_field *field, struct hid_usage *usage,
		unsigned long **bit, int *max)
{
	unsigned int index = usage->hid & HID_USAGE;

	if (!sega_buttons || (usage->hid & HID_USAGE_PAGE) != HID_UP_BUTTON ||
			index >= ARRAY_SIZE(sega_button_codes) ||
			!sega_button_codes[index])
		return 0;

	hid_map_usage_clear(hi, usage, bit, max, EV_KEY, sega_button_codes[index]);
	return 1;
}

static int eightbitdo_raw_event(struct hid_device *hdev,
		struct hid_report *report, u8 *data, int size)
{
	u8 hat;

	if (!sega_buttons || !dpad_as_stick ||
			data[0] != EIGHTBITDO_REPORT_ID ||
			size < EIGHTBITDO_REPORT_SIZE)
		return 0;

	hat = data[EIGHTBITDO_HAT] & EIGHTBITDO_HAT_MASK;
	if (hat >= EIGHTBITDO_HAT_COUNT)
		return 0;

	data[EIGHTBITDO_AXIS_X] = (hat >= 1 && hat <= 3) ? 255 : (hat >= 5) ? 0 : 127;
	data[EIGHTBITDO_AXIS_Y] = (hat >= 3 && hat <= 5) ? 255 : (hat == 7 || hat <= 1) ? 0 : 127;

	return 0;
}

static const struct hid_device_id eightbitdo_devices[] = {
	{ HID_USB_DEVICE(USB_VENDOR_ID_8BITDO, USB_DEVICE_ID_8BITDO_ADAPTER2_DINPUT) },
	{ }
};
MODULE_DEVICE_TABLE(hid, eightbitdo_devices);

static struct hid_driver eightbitdo_driver = {
	.name = "8bitdo",
	.id_table = eightbitdo_devices,
	.input_mapping = eightbitdo_mapping,
	.raw_event = eightbitdo_raw_event,
};

static int __init eightbitdo_init(void)
{
	return hid_register_driver(&eightbitdo_driver);
}

static void __exit eightbitdo_exit(void)
{
	hid_unregister_driver(&eightbitdo_driver);
}

module_init(eightbitdo_init);
module_exit(eightbitdo_exit);
MODULE_LICENSE("GPL");
