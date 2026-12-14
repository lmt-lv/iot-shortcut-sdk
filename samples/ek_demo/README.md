# ek_demo

Reads external sensors connected to the evaluation kit and sends their values to the IoT Shortcut platform. Use it as a template for applications that collect measurements.

Read the hello_c sample first: this sample uses the same start-up, boot OK bits and event callbacks.

## What it does

- Reads a potentiometer and sets an LED's brightness from it
- Tracks peak acceleration from a LIS3DH accelerometer
- Reads temperature and pressure from a BMP390 sensor
- Records all values every 5 minutes and uploads them to the platform

## Hardware

The sensors are not part of the evaluation kit. Connect them to the kit with jumper wires:

| Part | Connection |
|------|------------|
| Potentiometer | ADC input AIN0 (P0.13) |
| LED | PWM output P0.07 |
| LIS3DH accelerometer | I2C1 (SDA P0.20, SCL P0.21), address `0x18` |
| BMP390 temperature and pressure sensor | I2C1 (SDA P0.20, SCL P0.21), address `0x77` |

Both sensors share the I2C1 bus. The I2C1 pins come from the board definition, the rest is defined in `lmt9151som_nrf9151_ns.overlay`.

## How it works

### Device claiming

`main()` sets a claim token before starting the SDK:

```c
setClaimTokenUuid("00000000-0000-0000-0000-000000000000");
```

The platform uses the token to assign the device to your tenant and device type automatically. Replace the zeros with a claim token from the platform.

### Sensor threads

`appInit()` starts the BMP390 and two threads:

| Thread | Interval | Work |
|--------|----------|------|
| `lis3dhTask` | 1 ms | Reads acceleration and keeps the peak magnitude |
| `adcPwmTask` | 1 s | Reads the potentiometer and sets the LED brightness |

Each thread sets its own boot OK bit, see `inc/app_status_bits.h`. `EVENT_DEVICE_INIT_OK` comes only when the main application, the ADC/PWM thread and the LIS3DH thread have all started.

### Recording data

Every 5 minutes (`DATA_READ_PERIOD`), `readAndRecordData()` reads all values and adds them to the tape as one column:

```c
error = addColumnToTape(I_TAPE, DATA_READ_PERIOD, Data);
```

| Track | Value | Unit |
|-------|-------|------|
| 0 | Potentiometer position | % |
| 1 | Temperature | °C × 100 |
| 2 | Pressure | Pa |
| 3 | Peak acceleration since the last reading | m/s² × 100 |

Values are integers, so temperature and acceleration are multiplied by 100 to keep two decimals. Reading the peak acceleration resets it.

### Uploads

`setUplinkTimeout(5)` uploads recorded data every 5 minutes.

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

Every 5 minutes the sample prints the values it records, for example:

```
Pot: 42%, Temp: 21.53 C, Pressure: 101325 Pa, Accel max: 9.81 m/s^2
```

## Files

| File | Purpose |
|------|---------|
| `src/main.c` | Start-up, event callbacks, recording loop |
| `src/adc_pwm.c` | Potentiometer and LED |
| `src/lis3dh.c` | Accelerometer |
| `src/bmp.c` | Temperature and pressure sensor |
| `src/terminal_cmd_handler.c` | Terminal commands |
| `inc/app_status_bits.h` | Boot OK bits |
| `lmt9151som_nrf9151_ns.overlay` | Sensor and LED connections |
| `prj.conf` | Kconfig settings: `CONFIG_LMTSDK=y` enables the SDK, plus ADC, PWM, I2C and sensors |
