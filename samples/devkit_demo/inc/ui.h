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
 * @file ui.h
 * @brief Interface for the onboard button and LED
 *
 * This header provides functions to:
 *   - Set up the button (GPIO10, active low) and LED (GPIO11, active high)
 *   - Turn the LED on for a given time
 */

#ifndef UI_H
#define UI_H

#include <stdint.h>

/**
 * @brief Button press callback prototype.
 *
 * Called from interrupt context, so it must not block.
 */
typedef void (*ButtonPressHandler)(void);

/**
 * @brief Set up the LED and the button.
 *
 * @param on_press Function called on every debounced press
 * @return 0 on success, negative error code on failure
 */
int uiInit(ButtonPressHandler on_press);

/**
 * @brief Turn the LED on for the given time, then off.
 *
 * Safe to call from interrupt context. If the LED is already on for longer than requested, the
 * longer time is kept, so a short click pulse does not cut an uplink pulse short.
 *
 * @param on_ms LED on time in milliseconds
 */
void ledPulse(uint32_t on_ms);

#endif // UI_H
