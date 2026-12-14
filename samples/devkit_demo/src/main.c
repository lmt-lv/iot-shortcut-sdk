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
 * @file main.c
 * @brief Main application file for the development kit demo LMT SDK sample
 *
 * This file shows the basic building blocks of an application on the development kit:
 *   - The SDK mailer uplinks every UPLINK_PERIOD_MIN minutes (setUplinkTimeout())
 *   - Every button press is counted and the LED turns on for LED_CLICK_ON_MS
 *   - On every uplink start the click count is added to the uplink and zeroed, and the LED turns
 *     on for LED_UPLINK_ON_MS
 *   - GNSS runs in the background; every fix is printed and the SDK adds the latest fix to the
 *     uplink by itself
 *
 * All timing values are in app_config.h.
 */

#include "app_config.h"      // Application settings
#include "app_status_bits.h" // For tracking system startup status
#include "lmt_sdk_app.h"     // Main application header (includes core SDK and command handler)
#include "ui.h"              // For the onboard button and LED

// Indices for storing data in the Data array (tracks)
#define CLICK_COUNT_INDEX 0 // Button presses since the previous uplink

// Uplink period in seconds, the period of each tape column (SEC_PER_MIN comes from Zephyr)
#define UPLINK_PERIOD_S (UPLINK_PERIOD_MIN * SEC_PER_MIN)

// Button presses since the previous uplink. Written from interrupt context, so it is atomic
static atomic_t click_count;

/**
 * @brief Button press handler, counts the press and flashes the LED.
 *
 * Called from interrupt context for every debounced press.
 */
static void onButtonPress(void)
{
    atomic_inc(&click_count);
    ledPulse(LED_CLICK_ON_MS);
}

/**
 * @brief GNSS fix handler.
 *
 * Is called when a GNSS fix is acquired. Data from the fix is printed to the log.
 * The SDK attaches the latest fix to the next uplink by itself, so nothing is sent from here.
 *
 * @param gnssOutput Pointer to a structure containing acquired GNSS fix data.
 */
static void handleGnssFix(const GnssFix *gnssOutput)
{
    logInfoFormatted("GNSS fix %02u:%02u:%02u,%.06f,%.06f,%.06f", gnssOutput->datetime.hour,
                     gnssOutput->datetime.minute, gnssOutput->datetime.seconds,
                     gnssOutput->latitude, gnssOutput->longitude, (double)gnssOutput->accuracy);
}

/**
 * @brief Application setup/init code
 *
 * This function initializes the button and LED, and starts GNSS acquisition.
 * A failing module is logged and skipped, so the rest of the application keeps working.
 */
void appInit(void)
{
    int err = 0;

    // Set the boot OK mask: when all required modules are initialized,
    // the system will generate an EVENT_DEVICE_INIT_OK event.
    setUserBootOkMask(APP_BOOT_OK);

    // Initialize the button and LED
    err = uiInit(onButtonPress);
    if(err)
    {
        logError("UI init failed, err: %d", err);
    }
    else
    {
        setBootOkBit(UI_BOOT_OK_BIT);
    }

    // Start GNSS acquisition
    GnssSettings gnss_settings = {
        .fix_interval = GNSS_FIX_INTERVAL_S,
        .fix_retry = GNSS_FIX_RETRY_S,
        .dynamics_mode = GENERAL_PURPOSE,
        .callback = handleGnssFix,
    };
    err = startGnss(&gnss_settings);
    if(err)
    {
        logError("GNSS start failed, err: %d", err);
    }

    // Indicate that the main application has started successfully
    setBootOkBit(MAIN_BOOT_OK_BIT);
}

/**
 * @brief Add the click count to the tape and zero it.
 *
 * The count is taken and zeroed in one atomic step, so a press that arrives meanwhile is counted
 * in the next uplink instead of being lost.
 */
static void recordClickCount(void)
{
    int32_t Data[MAX_TRACKS_COUNT] = {0}; // Array to hold all data
    Data[CLICK_COUNT_INDEX] = (int32_t)atomic_set(&click_count, 0);

    logInfoFormatted("Button clicks since last uplink: %d", Data[CLICK_COUNT_INDEX]);

    int error = 0;
    // Add the data to the tape (buffer for sending)
    error = addColumnToTape(I_TAPE, UPLINK_PERIOD_S, Data);
    if(error < 0)
    {
        logError("Could not add click count to tape", error);
    }
}

/**
 * @brief Event callback functions
 *
 * The SDK uses an event-driven architecture where each SOM event has a corresponding callback
 * function. Users implement only the callbacks they need to handle specific events.
 *
 * Event naming pattern: EVENT_DEVICE_INIT_OK -> onDeviceInitOk (remove "EVENT_" prefix, camelCase)
 * Full list of available events is in `lmt_som_event_emitter.h`.
 *
 * To handle an event, simply implement its callback function with the signature:
 *   void onEventName(const void *p_data, int i_data)
 *
 * Unimplemented callbacks are ignored by the SDK.
 */
void onDeviceInitOk(const void *p_data, int i_data)
{
    logInfo("All system parts initialized successfully");
}

void onTerminalCmd(const void *p_data, int i_data)
{
    // Perform the requested command and send the result
    sendEventCmdRes(runTerminalCmd(p_data, i_data));
}

/**
 * @brief Uplink start handler.
 *
 * Called from the mailer thread every time it wakes up to send, before it packs the tape, so the
 * click count added here goes out in this uplink. Resend retries don't raise this event, so a retry
 * doesn't zero the count again.
 */
void onUlStart(const void *p_data, int i_data)
{
    ledPulse(LED_UPLINK_ON_MS);
    recordClickCount();
}

/**
 * @brief Main application entry point
 *
 * Initializes the SDK and user application. All further work happens in the SDK threads and the
 * event callbacks above, so the main thread just sleeps.
 *
 * @return Returns error code (should never return in normal operation)
 */
int main(void)
{
    // Set claim token UUID; the portal uses it to auto-claim the device
    // to a specific tenant and device type.
    // To take effect provide your actual claim token UUID.
    setClaimTokenUuid("00000000-0000-0000-0000-000000000000");

    // Set uplink period in minutes (how often data is sent to server)
    setUplinkTimeout(UPLINK_PERIOD_MIN);
    // Initialize the LMT SDK (sets up core system functions)
    lmtInit();
    // Set firmware version so its uploaded to portal
    addFWVersionToUpMessage(CONFIG_MCUBOOT_IMGTOOL_SIGN_VERSION);
    // Initialize the user application (button, LED, GNSS)
    appInit();

    while(1)
    {
        k_sleep(K_FOREVER);
    }

    return 0;
}
