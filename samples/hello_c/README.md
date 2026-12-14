# hello_c

The smallest IoT Shortcut SDK application. Start here: it shows the structure every SDK application follows.

## What it does

- Starts the SDK and connects to the IoT Shortcut platform
- Prints `Hello world!` when the device has started
- Uploads to the platform every 3 minutes
- Runs terminal commands sent from the platform

## How it works

### Start-up

`main()` sets the firmware version, then starts the SDK and the application:

```c
addFWVersionToUpMessage(CONFIG_MCUBOOT_IMGTOOL_SIGN_VERSION);
lmtInit();  // start the SDK first
usrInit();  // then the application
```

The firmware version comes from `CONFIG_MCUBOOT_IMGTOOL_SIGN_VERSION` in `prj.conf` and is sent in the first uplink.

### Boot OK bits

The SDK reports the device as started only after the application confirms it is ready. `usrInit()` registers one status bit and sets it:

```c
setUserBootOkMask(MAIN_BOOT_OK_VAL);
setBootOkBit(MAIN_BOOT_OK_BIT);
```

When all bits in the mask are set, the SDK emits `EVENT_DEVICE_INIT_OK`. An application with several modules can give each its own bit.

### Event callbacks

The SDK calls a function for each event. Implement only the ones you need, unimplemented ones are ignored. The name is the event name without `EVENT_`, in camelCase:

```c
void onDeviceInitOk(const void *p_data, int i_data)  // EVENT_DEVICE_INIT_OK
{
    logInfo("Hello world!");
}
```

All events are listed in `lmt_som_event_emitter.h`.

### Uploads

The main loop calls `triggerUpload()` every 3 minutes (`MAILER_LOOP_TIME`), which packs radio data and uploads it.

### Terminal commands

Terminal commands are sent from the IoT Shortcut portal. The device receives a command in reply to its next upload. `onTerminalCmd()` passes it to `runTerminalCmd()` in `src/terminal_cmd_handler.c` and sends the result back with `sendEventCmdRes()`:

| Command | Action |
|---------|--------|
| `E` | Erase the log files from flash |
| `L` | Write a test entry to the log |
| `R` | Reboot after 10 seconds |

## Build and run

Build for the `lmt9151som/nrf9151/ns` board target and flash, as described in Getting started.

Open a serial terminal at 115200 baud. When the device has started and connected, you see:

```
Hello world!
```

## Files

| File | Purpose |
|------|---------|
| `src/main.c` | Start-up, event callbacks and upload loop |
| `src/terminal_cmd_handler.c` | Terminal commands |
| `prj.conf` | Kconfig settings: `CONFIG_LMTSDK=y` enables the SDK, plus the firmware version |
| `etc/COAP.json` | Platform connection settings |
| `sysbuild/`, `sysbuild.conf` | Bootloader, multi-image build, `merged.hex` and flash runner |
