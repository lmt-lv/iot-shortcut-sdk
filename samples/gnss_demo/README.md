# gnss_demo

Gets a GNSS fix every minute and sends it to the IoT Shortcut platform with the current cell ID. Use it as a starting point for tracking applications.

Read the hello_c sample first: this sample uses the same start-up and event callbacks.

## What it does

- Starts GNSS and tries to get a fix every 60 seconds
- Prints each fix: time, latitude, longitude and accuracy
- Records the current cell ID with each fix
- Uploads each fix to the platform as soon as it arrives

## Hardware

A GNSS antenna connected to the evaluation kit. GNSS needs a clear view of the sky, so test outdoors or next to a window.

## How it works

### Device claiming

Like ek_demo, `main()` sets a claim token before starting the SDK. Replace the zeros with a claim token from the platform:

```c
setClaimTokenUuid("00000000-0000-0000-0000-000000000000");
```

### Starting GNSS

`appInit()` configures GNSS and starts it:

```c
GnssSettings gnss_settings =
{
    .fix_interval  = FIX_INTERVAL_S,  // 60 s
    .fix_retry     = FIX_RETRY_S,     // 45 s
    .dynamics_mode = GENERAL_PURPOSE,
    .callback      = handleGnssFix,
};
startGnss(&gnss_settings);
```

| Setting | Meaning |
|---------|---------|
| `fix_interval` | GNSS mode and seconds between fix attempts, see below |
| `fix_retry` | Maximum seconds spent on one attempt. The first attempt always takes up to 60 s. |
| `dynamics_mode` | Expected movement: `STATIONARY`, `PEDESTRIAN`, `GENERAL_PURPOSE` or `AUTOMOTIVE` |
| `callback` | Function called with each fix |

`fix_interval` sets the GNSS mode:

| Value | Mode |
|-------|------|
| `10` to `65535` | Periodic: a fix attempt every `fix_interval` seconds |
| `1` | Continuous: GNSS runs all the time |
| `0` | Single fix: one fix, then GNSS stops |

Keep `fix_interval` about 10 s or more above `fix_retry`. Otherwise, when no fix is found, GNSS keeps searching without a break and uses more power.

GNSS is enabled in the device settings by default. If it has been turned off with `setGnssFlag(false)`, `startGnss()` returns `-EACCES`.

### Handling a fix

The SDK calls `handleGnssFix()` with each fix. The sample:

1. Prints the time, latitude, longitude and accuracy.
2. Reads the current cell ID and adds it to the tape (track 0).
3. Calls `triggerUpload()`, so the fix is sent straight away.

The SDK adds the fix to the uplink itself. The application only decides what else to send with it.

### Uploads

`setUplinkTimeout(5)` also uploads every 5 minutes, so recorded data is sent even without a new fix.

### Terminal commands

Terminal commands are sent from the IoT Shortcut portal. The device receives a command in reply to its next upload and runs it in `onTerminalCmd()`.

| Command | Action |
|---------|--------|
| `E` | Erase the log files from flash |
| `R` | Reboot |

## Build and run

Build for the `lmt9151som/nrf9151/ns` board target and flash, as described in Getting started.

Open a serial terminal at 115200 baud. After start-up you see:

```
All system parts initialized successfully
```

With each fix the sample prints time, latitude, longitude and accuracy in metres, for example:

```
12:34:56,56.946285,24.105078,4.200000
```

## Files

| File | Purpose |
|------|---------|
| `src/main.c` | Start-up, GNSS settings, fix handler |
| `src/terminal_cmd_handler.c` | Terminal commands |
| `prj.conf` | Kconfig settings. `CONFIG_LMTSDK=y` enables the SDK |
