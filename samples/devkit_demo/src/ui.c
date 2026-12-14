/*
 * Copyright 2026 Latvijas Mobilais Telefons
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @file ui.c
 * @brief Onboard button and LED handling
 *
 * The LED and the button are defined in the board overlay (aliases led0 and sw0).
 *
 * The LED is turned off by a one-shot kernel timer, so a pulse does not block any thread. The
 * button raises an interrupt on press; the interrupt handler only checks the level and the debounce
 * time and calls the user callback.
 */

#include "ui.h"
#include "app_config.h"
#include "lmt_storage_manager.h" // For log functions
#include <zephyr/drivers/gpio.h>
#include <zephyr/spinlock.h>

#define LED_ON         1
#define LED_OFF        0
#define BUTTON_PRESSED 1

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

static struct gpio_callback button_cb_data;
static ButtonPressHandler button_handler;

// Uptime of the last accepted press. Starts one debounce time in the past so the first press counts
static int64_t last_press_ms = -BUTTON_DEBOUNCE_MS;

// Serializes ledPulse() calls from the button interrupt and the mailer thread
static struct k_spinlock led_lock;

/**
 * @brief LED timer handler, turns the LED off at the end of a pulse.
 */
static void ledTimerHandler(struct k_timer *timer)
{
    gpio_pin_set_dt(&led, LED_OFF);
}

K_TIMER_DEFINE(led_timer, ledTimerHandler, NULL);

/**
 * @brief Button interrupt handler.
 *
 * Accepts the press only when the pin level reads as pressed and the debounce time has passed since
 * the last accepted press.
 */
static void buttonPressed(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    int64_t now = k_uptime_get();

    if(gpio_pin_get_dt(&button) != BUTTON_PRESSED)
    {
        return;
    }

    if(now - last_press_ms < BUTTON_DEBOUNCE_MS)
    {
        return;
    }

    last_press_ms = now;

    if(button_handler != NULL)
    {
        button_handler();
    }
}

int uiInit(ButtonPressHandler on_press)
{
    int error = 0;

    if(!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&button))
    {
        logWarning("UI: GPIO not ready");
        return -ENODEV;
    }

    error = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if(error)
    {
        logError("UI: LED configure failed, err: %d", error);
        return error;
    }

    error = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if(error)
    {
        logError("UI: button configure failed, err: %d", error);
        return error;
    }

    button_handler = on_press;
    gpio_init_callback(&button_cb_data, buttonPressed, BIT(button.pin));
    error = gpio_add_callback_dt(&button, &button_cb_data);
    if(error)
    {
        logError("UI: button callback add failed, err: %d", error);
        return error;
    }

    // Interrupt on the press edge only (active low, so on the falling edge)
    error = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
    if(error)
    {
        logError("UI: button interrupt configure failed, err: %d", error);
        return error;
    }

    return 0;
}

void ledPulse(uint32_t on_ms)
{
    // Disable interrupts
    k_spinlock_key_t key = k_spin_lock(&led_lock);

    // Keep a longer pulse that is already running
    if(k_timer_remaining_get(&led_timer) < on_ms)
    {
        gpio_pin_set_dt(&led, LED_ON);
        k_timer_start(&led_timer, K_MSEC(on_ms), K_NO_WAIT);
    }

    k_spin_unlock(&led_lock, key);
}
