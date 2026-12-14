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
 * @file app_status_bits.h
 * @brief Defines status bits for tracking system startup success.
 *
 * Each module (main application, button/LED) has a unique "boot OK" bit. When all of them are set,
 * the SDK generates an EVENT_DEVICE_INIT_OK event.
 */

#ifndef APP_STATUS_BITS_H
#define APP_STATUS_BITS_H

// Main application boot OK bit: set when the main application starts successfully
#define MAIN_BOOT_OK_BIT FIRST_USER_STATUS_BIT
#define MAIN_BOOT_OK_VAL BIT(MAIN_BOOT_OK_BIT)

// UI boot OK bit: set when the button and LED initialize successfully
#define UI_BOOT_OK_BIT (FIRST_USER_STATUS_BIT + 1)
#define UI_BOOT_OK_VAL BIT(UI_BOOT_OK_BIT)

// All modules started successfully
#define APP_BOOT_OK (MAIN_BOOT_OK_VAL | UI_BOOT_OK_VAL)

#endif // APP_STATUS_BITS_H
