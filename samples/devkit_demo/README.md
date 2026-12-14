# devkit_demo

Uses the button and LED on the IoT Shortcut Development Kit: counts button presses and uploads the count to the IoT Shortcut platform every minute, with the latest GNSS fix. No extra parts are needed apart from a GNSS antenna.

Read the hello_c sample first: this sample uses the same start-up, boot OK bits and event callbacks.

## What it does

- Counts presses of the onboard button and flashes the LED on each press
- Uploads every minute, with the number of presses since the previous upload
- Turns the LED on for 3 seconds when an upload starts
- Runs GNSS in the background and prints each fix

## Hardware

| Part | Connection |
|------|------------|
| Button | GPIO 10, active low |
| LED | GPIO 11, active high |
| GNSS antenna | Antenna connector of the Development Kit |

The button and LED are on the Development Kit. Their connections are defined in `lmt9151som_nrf9151_ns.overlay`. The button is detected with the low-power GPIO sense mechanism, not a GPIOTE channel.

## How it works

### Device claiming

`main()` sets a claim token before starting the SDK. Replace the zeros with a claim token from the platform:

```c
setClaimTokenUuid("00000000-0000-0000-0000-000000000000");
```

### Button and LED

`src/ui.c` sets up the button and LED. On each press, `onButtonPress()` increments the count and flashes the LED:

```c
atomic_inc(&click_count);
ledPulse(LED_CLICK_ON_MS);
```

It runs in interrupt context, so the count is an `atomic_t`. Presses closer together than `BUTTON_DEBOUNCE_MS` are ignored as contact bounce. A short press flash doesn't cut a longer upload flash short.

### Adding data right before an upload

Unlike ek_demo, this sample doesn't record data on its own timer. It lets the SDK decide when to upload and adds the data just in time:

1. `setUplinkTimeout(UPLINK_PERIOD_MIN)` makes the SDK upload every minute.
2. When an upload starts, the SDK emits `EVENT_UL_START` and calls `onUlStart()`, before it packs the tape.
3. `onUlStart()` flashes the LED, reads and zeroes the click count in one atomic step, and adds it to the tape:

```c
void onUlStart(const void *p_data, int i_data)
{
    ledPulse(LED_UPLINK_ON_MS);
    recordClickCount();
}
```

The count goes out in the same upload. A press during this step is counted in the next upload, and retries of a failed upload don't zero the count again.

### Uplink data

| Track | Value |
|-------|-------|
| 0 | Button presses since the previous upload |

The SDK adds the latest GNSS fix and radio data itself.

### GNSS

GNSS runs with the same settings as gnss_demo: a fix attempt every 60 seconds, up to 45 seconds each. The fix handler only prints the fix. The SDK adds the latest fix to the next upload.

### Boot OK bits

`EVENT_DEVICE_INIT_OK` comes once both the main application and the button and LED (`UI_BOOT_OK_BIT`) have started. If the button and LED or GNSS fail to start, the error is logged and the rest of the application keeps working.

### Terminal commands

Terminal commands are sent from the IoT Shortcut portal. The device receives a command in reply to its next upload and runs it in `onTerminalCmd()`.

| Command | Action |
|---------|--------|
| `E` | Erase the log files from flash |
| `R` | Reboot |

## Configuration

All settings are in `inc/app_config.h`:

| Macro | Default | Meaning |
|-------|---------|---------|
| `UPLINK_PERIOD_MIN` | 1 | Minutes between uploads (1 to 1200) |
| `LED_CLICK_ON_MS` | 200 | LED on time after a button press |
| `LED_UPLINK_ON_MS` | 3000 | LED on time when an upload starts |
| `BUTTON_DEBOUNCE_MS` | 20 | Minimum time between counted presses |
| `GNSS_FIX_INTERVAL_S` | 60 | Seconds between GNSS fix attempts |
| `GNSS_FIX_RETRY_S` | 45 | Maximum seconds for one fix attempt |

## Build and run

Build for the `lmt9151som/nrf9151/ns` board target and flash, as described in Getting started.

Open a serial terminal at 115200 baud. After start-up you see:

```
All system parts initialized successfully
```

Press the button a few times: the LED flashes on each press. When an upload starts, the LED stays on for 3 seconds and the sample prints the count, for example:

```
Button clicks since last uplink: 3
```

With each GNSS fix it prints time, latitude, longitude and accuracy in metres, for example:

```
GNSS fix 12:34:56,56.946285,24.105078,4.200000
```

## Files

| File | Purpose |
|------|---------|
| `src/main.c` | Start-up, event callbacks, click count, GNSS fix handler |
| `src/ui.c` | Button and LED |
| `src/terminal_cmd_handler.c` | Terminal commands |
| `inc/app_config.h` | Application settings |
| `inc/app_status_bits.h` | Boot OK bits |
| `lmt9151som_nrf9151_ns.overlay` | Button and LED connections |
| `prj.conf` | Kconfig settings. `CONFIG_LMTSDK=y` enables the SDK |
| `sysbuild/`, `sysbuild.conf` | Bootloader, multi-image build, `merged.hex` and flash runner |
