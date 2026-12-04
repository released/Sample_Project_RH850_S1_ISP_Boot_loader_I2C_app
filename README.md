# Sample_Project_RH850_S1_ISP_Boot_loader_I2C_app

[繁體中文](README.zh-TW.md) | [English](README.md)

Independent RH850/F1KM-S1 I2C app project for EVM R7F701684/16MHz.

| Item | Configuration |
| --- | --- |
| Boot/App | Boot64KiB,App10000,metadata10100/256bytes,EBASE10200,INTBP10400/512entries,code11000 |
| I2C data | RIIC1 SCL P8_1,SDA P8_0,7-bit0x20,100kHz |
| Diagnostic Log | RLIN30 TX P0_2 / RX P0_3, 115200 8-N-1, on-board UART/USB via J14 |
| Flash | FCL32KiB App erase,256-byte page write;RAM copy/ECC-safe read guards |

- Edit app_image_config.h and app_irq_handlers.h for App identity and IRQs. image_metadata_config.h owns MCU/Flash/format;isp_transport_config.h owns the selected bus.
- CS+ / CC-RH Build or Rebuild is the normal entry; existing hooks use PowerShell.
- Optional build.ps1 runs from this project root.
- Boot uses DefaultBuild/boot0000_FFFF.hex;App uses its project-named _update.bin; Transfer uses its project-named standalone HEX.
- The build report summarizes actual linked data.
- After Smart Configurator Generate Code, run Rebuild or the same build.ps1 entry.
- Its hooks recreate owned projections and validate the linked metadata, all512 IRQ entries and RAM execution sections.
- App-only builds preserve the paired Boot.
- An I2C command that requests a reset takes effect after the complete reply and STOP.
- Source warnings are cleared; the current CC-RH environment still reports license diagnostics and the reviewed prebuilt-library .text alignment mismatch.
- The project-named _update.bin is the input to I2C ISP.
- The installed App reports readiness and its metadata after startup.

## App timing test images

A successful App build also produces FF-filled test BINs under `test_bins/auto/`.
Open `test_bins/auto/index.html` to select an image by actual size, CRC and hash.
The set includes supported Flash-budget tiers and the declared App capacity;
tiers smaller than the executable or larger than physical Flash are skipped.
The packaged `DefaultBuild/*_update.bin`, code, IRQ tables and release settings
remain unchanged. Only test-image length, FF padding and final CRC are updated.
Automatic rebuilds refresh this one owned set; changed or unknown files stop
replacement. Manual `generate_test_bins.bat` creates a separate batch.
Use the matching ISP workflow and keep its JSON/HTML operation report for timing.
See the [test-image guide](https://released.github.io/slide_boot_loader_for_RL78/#device-test-images).

## Related examples and operation

[Transfer](https://github.com/released/Sample_Project_RH850_S1_I2C_Slave_Transfer) | [Boot](https://github.com/released/Sample_Project_RH850_S1_ISP_Boot_loader_I2C) | [RH850 I2C guide](https://released.github.io/slide_boot_loader_for_RH850/i2c-device.html#upgrade-rh850-i2c)

## User code entry

`custom_func.c` provides `hardware_init()` for initialization and `loop()` for
foreground service. Add application initialization and foreground work through
these callbacks, retaining the existing communication service calls.
The selected main/startup adapter owns entry and handoff. Generated peripheral
files remain under `src/`; retain the project's MTPJ source selection when using
Code Generator or Smart Configurator, then rebuild to validate the image and vectors.

## Project layout and standalone build

This project includes its own source files, configuration headers and build tools.
A sibling Boot, App or Transfer checkout is not required to compile it.
Keep the project directory name aligned with its `.mtpj` filename; remove a ZIP download suffix when necessary.
Build with CS+ Rebuild, or run the local PowerShell entry:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
```

| Location | Responsibility |
| --- | --- |
| `custom_func.c` | Project initialization in `hardware_init()` and recurring work in `loop()`; runtime orchestration stays here |
| `hal/can` | CAN service, controller driver and CAN adapter, when used by this project |
| `hal/device` | Device, clock, peripheral and CPU handoff APIs |
| `hal/image` | Metadata parser/profile, image validation and software CRC |
| `hal/flash` | Flash access/geometry APIs, when required by the selected image |
| `hal/isp` | Update/Transfer protocol and transport processing APIs |
| Root configuration headers | Local MCU/Flash, handoff and communication contract |
| `tools` and root PowerShell helpers | Local metadata/IRQ generation and linked-image checks |
| `src` | Code Generator or Smart Configurator peripheral sources |

Only the sources registered in this project's CS+ configuration are linked.
Generated main/vector implementations must not become a second active entry.
Retain the `custom_func.c` callbacks and the selected startup adapter after code generation.

- Boot and App each carry local contracts. Keep MCU, Flash layout, image format, IRQ ABI, handoff and communication settings compatible when installing a pair.
- Edit App releases in `app_image_config.h` and `app_irq_handlers.h` in the App project. Rebuild the selected App to regenerate metadata, vectors, update BIN and timing BINs.
- An App-only build does not require Boot sources and does not rewrite Boot. Optional combined-image packaging may read validated Boot artifacts when available.

## Diagnostic text output

The project-local `retarget_config.h` selects the formatter at compile time:

```c
#define TINY_PRINTF_FULL 1 /* 1: Full C99-format mode; 0: Current mode. */
```

Rebuild after changing the mode. Full is the default and supports C99 integer,
string/character, pointer, `f/F/e/E/g/G/a/A`, `n`, `hh/h/l/ll/j/z/t/L`, flags,
numeric/dynamic width and precision. Current retains the existing format subset,
finite rounding and attempted-character counts. Both retain streamed precision
and the project's finite UART0 wait; ISP data uses its independent interface.

```c
#include "retarget.h"
/* Foreground, after UART0 initialization. Use types matching each format. */
tiny_printf("counter=%lu status=0x%08lX\r\n", counter, status);
tiny_printf("voltage=%*.*f size=%zu\r\n", 12, 3, voltage, size);
```

Full uses fixed C locale and nearest/ties-to-even rounding. Its exact decimal
conversion does not delegate to the vendor `printf`. Double/long-double precision
follows the selected CC-RH `-Xdbl_size` setting (both types must match); extra
printed decimals do not add floating-point precision. `%lc`/`%ls` accept C-locale
ASCII wide characters; unrepresentable characters return a negative result.
Ordinary `%s` copies encoded bytes. `%p` uses hexadecimal `0x...`, including
`0x0` for null; pointer notation is implementation-defined by the C standard.

Full returns the count accepted by UART, or a negative result on format/count/
encoding errors or UART timeout. This is not receiver/wire acknowledgement.
`SendChar()` returns the accepted unsigned byte or -1 on its existing wait bound.
Current mode ignores the hook error and retains attempted-output counts.
Format in foreground code, not in an ISR or Flash P/E path.

Format examples and the mode table are described in the
[RH850 Log guide](https://released.github.io/slide_boot_loader_for_RH850/app-development.html#rh850-runtime-log).

## UART0 local console

- Diagnostic UART0 uses115200,8-N-1; UART1 or I2C retains binary ISP traffic.
- `z` or `Z` requests a normal MCU reset after the current reply completes; I2C includes final NACK/STOP.
- Foreground RX/TX traces show16-bit sequence, command, length and complete validated payload. `LOG_DROP` counts discarded text records.
- G16 services text from existing packet buffers for at most200ms before accepting another framed request; other MCUs use bounded snapshot queues.

## Role and startup flow

- Role: App.
- [RH850 / I2C Boot/App flow and platform differences](https://released.github.io/slide_boot_loader_for_RH850/architecture.html#boot-flow-rh850-i2c).
- Transfer uses its own programmer HEX and has no Flash-update path.
- Boot and App must retain matching image and IRQ contracts.
