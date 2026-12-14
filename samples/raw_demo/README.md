# raw_demo

Sends payloads in your own format to the IoT Shortcut platform. The SDK uploads the bytes exactly as given, without packing them into its telemetry format. Use it when your device or backend already has its own data format.

Read the hello_c sample first: this sample uses the same start-up and event callbacks. GNSS is set up the same way as in gnss_demo.

## What it does

- Switches the uplink to raw mode
- Every 3 minutes sends the next payload from a table, taking turns between a binary and a text payload
- Starts GNSS and prints each fix

## Hardware

A GNSS antenna connected to the evaluation kit. GNSS needs a clear view of the sky, so test outdoors or next to a window.

## How it works

### Device claiming

Like ek_demo, `main()` sets a claim token before starting the SDK. Replace the zeros with a claim token from the platform:

```c
setClaimTokenUuid("00000000-0000-0000-0000-000000000000");
```

### Raw mode

`appInit()` starts GNSS, then switches the uplink to raw mode:

```c
setUlDataMode(UL_MODE_RAW);
```

In raw mode the SDK sends the buffer you give it as-is. Call `setUlDataMode(UL_MODE_NORMAL)` to go back to the SDK's telemetry format.

### Payloads

The payloads are listed in `raw_payloads[]`:

| Payload | Bytes |
|---------|-------|
| `RAW_HEX` | `DE AD BE EF 00 CA FE BA BE` |
| `RAW_UTF8` | `Hello, IoT`, without the terminating NUL |

To send another payload, add a buffer and an entry to the table. Use `RAW_PAYLOAD()` for byte arrays and `RAW_PAYLOAD_STR()` for strings, which leaves out the terminating NUL.

### Sending

Every 3 minutes (`MAILER_LOOP_TIME`), `sendNextRawPayload()` passes the next payload to the SDK:

```c
setRawData(payload->data, payload->len, true);
```

`true` uploads it straight away instead of waiting for the next uplink period.

The SDK keeps the pointer, not a copy of the data. The buffer must stay valid until it is sent, so use static or global buffers, not local variables.

### GNSS

GNSS runs with the same settings as gnss_demo: a fix attempt every 60 seconds, up to 45 seconds each. The fix handler only prints the fix.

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

Every 3 minutes the sample prints the payload it sent:

```
Sent RAW_HEX payload, 9 bytes
Sent RAW_UTF8 payload, 10 bytes
```

With each GNSS fix it prints time, latitude, longitude and accuracy in metres, for example:

```
12:34:56, 56.946285, 24.105078, 4.200000
```

## Files

| File | Purpose |
|------|---------|
| `src/main.c` | Start-up, payload table, sending loop, GNSS fix handler |
| `src/terminal_cmd_handler.c` | Terminal commands |
| `prj.conf` | Kconfig settings. `CONFIG_LMTSDK=y` enables the SDK |
