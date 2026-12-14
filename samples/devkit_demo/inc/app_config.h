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
 * @file app_config.h
 * @brief Application settings for the development kit demo
 *
 * Change the values here to tune the application.
 */

#ifndef APP_CONFIG_H
#define APP_CONFIG_H

// Periodic uplink period in minutes, passed to setUplinkTimeout() (SDK range: 1 - 1200)
#define UPLINK_PERIOD_MIN 1

// LED on time after a button press
#define LED_CLICK_ON_MS 200

// LED on time when an uplink is started
#define LED_UPLINK_ON_MS 3000

// Presses closer together than this are treated as contact bounce and ignored
#define BUTTON_DEBOUNCE_MS 20

// Time between GNSS fix attempts, must be considerably larger than GNSS_FIX_RETRY_S
#define GNSS_FIX_INTERVAL_S 60

// Maximum time spent on one fix attempt. The first fix always uses 60 s
#define GNSS_FIX_RETRY_S 45

#endif // APP_CONFIG_H
