# IoT Shortcut SDK

The IoT Shortcut SDK runs on the LMT IoT Shortcut nRF9151 SoM and delivers your device data to the IoT Shortcut platform. It handles connection management, FOTA updates and logging, so you only write your application logic.

## Prerequisites

### Hardware
- LMT IoT Shortcut nRF9151 SoM and carrier board
- DAPLink probe, built into the IoT Shortcut Development Kit (default), or a J-Link programmer/debugger
- Board power supply (e.g. nRF PPK2)
- USB-UART bridge for serial debug output (optional)

### Software
- VS Code with the nRF Connect for VS Code extension
- nRF Connect SDK 3.4.1
- nRF Connect SDK Toolchain 3.4.1

## Get the SDK

Install the **IoT Shortcut SDK** VS Code plugin, or clone the repository:

```bash
git clone https://github.com/lmt-lv/iot-shortcut-sdk.git
```

## Add the board definition

The SoM board definition lives in the SDK's `boards` folder. Make it visible to the nRF Connect SDK in one of two ways:

- Add the SDK's `boards` folder to the board roots of the nRF Connect extension, see [Nordic's custom board guide](https://academy.nordicsemi.com/courses/nrf-connect-sdk-intermediate/lessons/lesson-3-adding-custom-board-support/topic/exercise-1/)
- Or copy the SDK's `boards` folder into your project's `boards` folder

## Build and flash your first sample

1. In VS Code, open the `samples/hello_c` folder.
2. Add a build configuration with the board target `lmt9151som/nrf9151/ns`.
3. Build the project.
4. Connect the probe and power the board, then flash.

The build also creates `build/merged.hex`, a single file with the bootloaders and the application.

The samples flash and debug with pyOCD through the Development Kit's DAPLink probe. To use a J-Link with nrfutil instead, set this in `sysbuild.conf`:

```
SB_CONFIG_LMT_DEVKIT_PYOCD=n
```

## Verify

1. Open a serial terminal on the USB-UART bridge at 115200 baud and reset the board to see the debug output.
2. When the SoM has started and connected, `Hello world!` is printed.
3. Every 3 minutes the sample uploads its data to the IoT Shortcut platform.

## Create your own application

Start from a copy of a sample, or add these to your project:

| File | Purpose |
|------|---------|
| `sysbuild/` folder | Bootloader and multi-image configuration |
| `sysbuild.conf` | Multi-image build settings, `merged.hex` and the flash runner |
| `etc/COAP.json` | Platform connection settings |
| `prj.conf` | Must contain `CONFIG_LMTSDK=y` to enable the SDK |

In your `CMakeLists.txt`, point `EXTRA_ZEPHYR_MODULES` to the SDK before `find_package(Zephyr)`:

```cmake
set(EXTRA_ZEPHYR_MODULES "/path/to/iot-shortcut-sdk")
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
```

## Next steps

Try the other samples:

- **ek_demo**: potentiometer, LIS3DH accelerometer and BMP390 environmental sensor
- **gnss_demo**: GNSS fixes handled in a callback
- **raw_demo**: unformatted payloads sent with `setRawData()`
- **devkit_demo**: Development Kit basics: uplink of the onboard button click count, LED feedback and GNSS location

## License

Licensed under the Apache License 2.0, see [LICENSE](https://github.com/lmt-lv/iot-shortcut-sdk/blob/HEAD/LICENSE).

Built on Nordic Semiconductor's nRF Connect SDK.

Copyright 2026 Latvijas Mobilais Telefons
