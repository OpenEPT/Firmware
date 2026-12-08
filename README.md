# OpenEPT — Energy Profiler Probe Firmware

[![OpenEPT](Documentation/img/logo.png)](https://openept.net)

**Open-source real-time firmware for high-speed energy profiling, programmable electronic load control, and battery-powered embedded system analysis.**

`STM32H7` · `FreeRTOS` · `16-bit ADC` · `1 MSPS/channel` · `Ethernet` · `CMake`

[Website](https://openept.net) · [Documentation](https://www.openept.net/pages/materials) · [Video tutorials](https://www.youtube.com/playlist?list=PLTG-EoxvlLos_3Sex3R0yfDCwpDYyRSOo)

![OpenEPT Energy Profiler Probe](Documentation/img/board-frontview.png)

## Why OpenEPT?

The **OpenEPT Energy Profiler Probe (EPP)** is an open-source measurement and control platform for understanding the energy consumption of battery-powered embedded devices. This repository contains its STM32H7 firmware, combining high-speed voltage/current acquisition, continuous Ethernet streaming, programmable electronic load operation, and firmware-synchronized energy debugging.

The firmware is built around **FreeRTOS** and organized into independently configurable services. Developers can inspect the implementation, adapt its behavior, and integrate the probe into custom measurement and automation workflows. The EPP is part of the wider OpenEPT ecosystem, which also includes a single-cell battery charger and desktop analysis software.

## At a glance

| Capability | Specification / implementation |
|---|---|
| Voltage and current acquisition | Simultaneous sampling, up to **1 MSPS per channel**, 16-bit ADC |
| Voltage measurement | **0–5 V**, 1 mV resolution |
| Current measurement | Multiple ranges, **75 mA to 3 A** (see hardware documentation for range selection) |
| Programmable load | **5 A peak / 3 A average**, 15 W continuous dissipation |
| Load profiles | Constant current, standard waveforms, and custom current profiles |
| Data transfer | Continuous UDP sample streaming; TCP commands and status |
| Energy debugging | Firmware synchronization markers and energy-point analysis |
| Protection | Reverse polarity, overcurrent, programmable overvoltage/undervoltage |
| RTOS / networking | FreeRTOS / lwIP |
| Build system | CMake, GNU Arm Embedded toolchain, STM32CubeIDE support |

> **Hardware required:** This repository provides the EPP firmware, not a standalone PC energy analyzer. For board design files, host software, and related resources, visit the [OpenEPT website](https://openept.net).

## Contents

- [Quick start](#quick-start)
- [Firmware architecture](#firmware-architecture)
- [Repository structure](#repository-structure)
- [Configuration](#configuration)
- [Build targets and outputs](#build-targets-and-outputs)
- [STM32CubeIDE workflow](#stm32cubeide-workflow)
- [Hardware overview](#hardware-overview)
- [Documentation and support](#documentation-and-support)
- [Contributing](#contributing)
- [Acknowledgments](#acknowledgments)

## Quick start

### Prerequisites

| Tool | Requirement |
|---|---|
| CMake | 3.22 or newer |
| GNU Arm Embedded GCC (`arm-none-eabi-gcc`) | Version 13 or newer; 14.x recommended |
| Build driver | GNU Make (preset default) or Ninja with an appropriately configured build |

Ensure `arm-none-eabi-gcc` is available on your `PATH`. The toolchain supplied with STM32CubeIDE can also be used.

From the repository root:

```bash
cd Source/ADFirmware
cmake --preset Debug
cmake --build --preset Debug
```

For a release build:

```bash
cmake --preset Release
cmake --build --preset Release
```

The build produces **two images**: the standard application and a separate hardware bring-up / production-test image. Artifacts are written to `Source/ADFirmware/build/Debug/` or `Source/ADFirmware/build/Release/`.

> **Note:** These commands build the firmware; they do not flash the board. Use an appropriate ST-LINK debug configuration in STM32CubeIDE for flashing and debugging.

## Firmware architecture

The firmware targets the STM32H7 platform and runs its application on the **Cortex-M7 (CM7)** core. FreeRTOS services divide device functionality into modular components.

```mermaid
flowchart TB
    HOST[OpenEPT desktop application]
    TCP[TCP control and status]
    UDP[UDP sample streaming]
    HOST <-->|Commands and status| TCP
    UDP -->|Samples| HOST
    subgraph FW[STM32H7 Cortex-M7 / FreeRTOS firmware]
      CTRL[Control service]
      STREAM[SamplesStream service]
      ED[Energy Debugger service]
      LOAD[Load service]
      DP[DPControl protection and discharge]
      CFG[Configuration service]
      NET[Network service / lwIP]
      DRV[Platform drivers / STM32 HAL]
      CTRL --- NET
      STREAM --- NET
      ED --- DRV
      LOAD --- DRV
      DP --- DRV
      CFG --- CTRL
    end
    TCP --- CTRL
    UDP --- STREAM
    DRV --- HW[ADC / DMA / DAC / GPIO / peripherals]
```

*Conceptual architecture; the diagram summarizes the main services rather than every task, interface, or data path.*

### Firmware services

| Service | Responsibility |
|---|---|
| `System` | System supervision, status RGB LED, link indication, error reporting, device name |
| `Control` | TCP control interface, command dispatch, host status links |
| `Network` | Ethernet/lwIP initialization and PHY link monitoring |
| `SamplesStream` | High-speed UDP sample streaming |
| `Load` | Programmable current sink and DAC control |
| `DPControl` | Discharge profiles and protection monitoring |
| `Configuration` | Persistent runtime parameters in nonvolatile memory |
| `ED` | Firmware-synchronized energy points |
| `Charger` | Interface to the external charger board |
| `FSystem` | littlefs file-system abstraction |
| `Logging` | UART debug logging |
| `EezDib` | EEZ DIB integration |

## Repository structure

The firmware project is located in `Source/ADFirmware`; its main application code is under `Source/ADFirmware/CM7/Core`.

```text
Source/ADFirmware/
├── CMakeLists.txt
├── CMakePresets.json
└── CM7/
    └── Core/
        ├── Application/Src/       # Startup and application entry point
        ├── Configuration/         # Compile-time settings
        ├── Drivers/Platform/      # Peripheral abstraction
        ├── HAL/                   # STM32 HAL
        ├── Middlewares/Services/  # FreeRTOS application services
        └── Startup/               # Reset and vector table
```

## Configuration

The main compile-time configuration is in:

`Source/ADFirmware/CM7/Core/Configuration/globalConfig.h`

This file contains `CONF_<MODULE>_*` macros controlling service enablement, task priorities and stacks, networking ports, buffer sizes, and protection defaults.

| File | Purpose |
|---|---|
| `globalConfig.h` | Application-wide compile-time configuration |
| `FreeRTOSConfig.h` | Scheduler, heap, hooks, kernel options |
| `lwipopts.h` | TCP/IP stack configuration |
| `stm32h7xx_hal_conf.h` | HAL module configuration |
| `main.h` | Shared board and pin definitions |

**Important distinction:** `Core/Configuration` stores compile-time settings, whereas `Middlewares/Services/Configuration` manages runtime settings persisted in nonvolatile memory.

## Build targets and outputs

| CMake target | `CONF_BRINGUP_ENABLE` | Purpose |
|---|---:|---|
| `ADFirmware_CM7` | `0` | Main EPP firmware |
| `ADFirmware_CM7_bringup` | `1` | Board bring-up / production-test firmware |

Build one target only:

```bash
cmake --build --preset Debug --target ADFirmware_CM7
cmake --build --preset Debug --target ADFirmware_CM7_bringup
```

Firmware version parameters `FW_VERSION` and `BRINGUP_VERSION` are required. The presets supply default values and can be overridden:

```bash
cmake --preset Release -DFW_VERSION=2.6.0 -DBRINGUP_VERSION=1.0.0
cmake --build --preset Release
```

The build creates `.elf`, `.bin`, `.hex`, and `.map` files for both targets and a generated `version.h` file under the selected build directory.

## STM32CubeIDE workflow

STM32CubeIDE **2.x or newer** supports importing the CMake project directly.

1. Install [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html).
2. Clone this repository or download its ZIP archive.
3. In STM32CubeIDE, select **File → Import → STM32 Project → STM32 CMake Project**.
4. Select `Source/ADFirmware`, containing `CMakeLists.txt` and `CMakePresets.json`.
5. Choose the `Debug` or `Release` preset and import.
6. Use **Build Project** to compile both targets.
7. For flashing/debugging, create an **STM32 C/C++ Application** debug configuration, choose the appropriate `.elf` file and ST-LINK probe.

Enable parallel builds under **Project → Properties → C/C++ Build → Behavior**, if needed.

## Hardware overview

The EPP board exposes the following connectors and indicators. See the [hardware documentation](https://www.openept.net/pages/materials) before connecting a battery or a device under test.

### Connectors

| PCB label | Interface | Description |
|---|---|---|
| `CHARGER` | Charger connection | External charger power and communication/control interface |
| `INPUT` | Battery input | XT30 battery connection |
| `OUTPUT` | DUT output | XT30 connection to the device under test |
| `5V POWER` | System power | 5 V barrel power connector |
| `RJ45` | Ethernet | Host communication |
| `J9` | DUT profiling | Firmware profiling interface |

### Status indicators

| PCB label | Meaning |
|---|---|
| `BAT DISABLE` | Battery disconnected from corresponding power path |
| `SINK DISABLE` | Programmable current sink inactive |
| `ACQUISITION` | Blinks during sample acquisition |
| `OVERVOLTAGE` | Overvoltage protection triggered |
| `UNDERVOLTAGE` | Undervoltage protection triggered |
| `OVERCURRENT` | Overcurrent protection triggered |
| `SYSTEM IDENTIFICATION` | RGB indication of device state |

### Hardware jumpers

| Jumper | Selection | Default | Alternatives / use |
|---|---|---|---|
| `J11` | Overvoltage reference | DAC | Fixed 12 V reference |
| `J12` | Voltage measurement input | Battery | Voltage reference for calibration |
| `J10` | Current sink voltage | Non-compensated | Compensated path for DAC offset adjustment |

**Board dimensions:** 200 × 100 × 30 mm. **Weight:** 136 g.

## Documentation and support

- [Project website](https://openept.net)
- [Developer materials and documentation](https://www.openept.net/pages/materials)
- [Official video playlist](https://www.youtube.com/playlist?list=PLTG-EoxvlLos_3Sex3R0yfDCwpDYyRSOo)

Use GitHub Issues in this repository to report reproducible firmware problems or suggest improvements. Include the firmware revision, hardware revision, reproduction steps, and relevant logs when available.

## Contributing

Contributions are welcome, including bug fixes, documentation improvements, new device services, and enhancements to the measurement and control workflow.

1. Fork the repository and create a focused branch (`feature/<name>` or `bug/<name>`).
2. Implement and test your change; document configuration or protocol changes.
3. Open a pull request describing the motivation, changes, and validation performed.

Please consult the developer [documentation](https://www.openept.net/pages/materials) before changing firmware behavior.

## Acknowledgments

OpenEPT development has received support from [NLnet](https://nlnet.nl/).

[![NLnet](https://nlnet.nl/image/logo_nlnet.svg)](https://nlnet.nl/)

---

**OpenEPT** — Open hardware, open firmware, and open tools for energy-aware embedded development.
