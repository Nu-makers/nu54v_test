/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

/* Debouncing time (milliseconds) */
#define DEBOUNCE_TIMEOUT_MS 20


/* Get the node identifier for button 1 through its alias sw0 */
#define SW0_NODE	DT_ALIAS(sw0) 

/* Get the device pointer, pin number, and pin's configuration flags through gpio_dt_spec
 */
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(SW0_NODE, gpios);

/* LED0_NODE is the devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(led0)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static struct gpio_callback button_cb_data;

/* Timer for debouncing */
static struct k_timer debounce_timer;

/* A variable that tracks the state of whether the button is pressed */
static volatile bool button_pressed_flag = false;

/**
 * @brief A function called when the debounce timer expires
 */
void debounce_timer_expiry_fn(struct k_timer *timer_id)
{
    // Re-read the button state at the time of timer expiration
    int val = gpio_pin_get_dt(&button);

    // If the button is still pressed, it is finally determined to be pressed.
    if (val == 1) {
        printk("Button pressed!\n");
		// Add the code to execute when the actual button is pressed here.
		// e.g., LED toggle, execute a specific function, etc.
		gpio_pin_toggle_dt(&led);
    }
}

void button_pressed(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    // Stop if a previously started timer exists (handle continuous chatter)
    k_timer_stop(&debounce_timer);
    // Start debounce timer
    k_timer_start(&debounce_timer, K_MSEC(DEBOUNCE_TIMEOUT_MS), K_NO_WAIT);    
}

int main(void)
{
	int ret;

	if (!device_is_ready(led.port)) {
		return -1;
	}
	/* Verify that the device is ready for use */
	if (!device_is_ready(button.port)) {
	    return -1;
    }

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return -1;
	}

	/* Configure the pin connected to the button to be an input pin and set its
	 * hardware specifications */
	ret = gpio_pin_configure_dt(&button, GPIO_INPUT); //important!! interrupt mode 
	if (ret < 0) {
		return -1;
	}

	ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
	
	if (ret < 0) {
		return -1;
	}

    /* Reset debounce timer */
    k_timer_init(&debounce_timer, debounce_timer_expiry_fn, NULL);	

	gpio_init_callback(&button_cb_data, button_pressed, BIT(button.pin));
	gpio_add_callback(button.port, &button_cb_data);

	printk("Press the button to see the effect.\n");

	k_sleep(K_FOREVER);


}