OpenEPT is an open-source hardware and software platform designed to help engineers measure, analyze, and optimize energy consumption in battery-powered embedded systems. Unlike conventional power analyzers that offer limited functionality and rely on proprietary software, OpenEPT combines energy profiling, programmable load emulation, and battery characterization in a single, fully open-source ecosystem. Its open architecture allows developers to easily extend its capabilities, customize its functionality, and integrate it into automated testing and measurement workflows.

[![Properties](Documentation/img/logo.png)](https://openept.net)

Official [youtube](https://www.youtube.com/playlist?list=PLTG-EoxvlLos_3Sex3R0yfDCwpDYyRSOo) channel 

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/M4M51XTW8X)

---
# Content
- [Features](#features)
- [Repository Structure](#repository-structure)
- [Import and build project](#import-and-build-project)
- [Contributor guide](#contributor-guide)
- [Documentation](#documentation)
- [Acknowledgments](#acknowledgments)


---
# Features

The OpenEPT Energy Profiler Probe (EPP) combines high-speed energy measurement, programmable load control, hardware protection, and device configuration in a single open-source platform. The main connectors, controls, indicators, and test interfaces available on the Energy Profiler Probe are shown below.

![OpenEPT Energy Profiler Probe](Documentation/img/board-frontview.png)

* Simultaneous voltage and current sampling at up to 1 MSPS per channel (16-bit ADC)
* Voltage: 0 to 5 V, 1 mV resolution
* Multiple current measurement ranges from 75 mA to 3 A
* Firmware synchronization markers and automated energy consumption analysis
* Programmable load: up to 5 A peak / 3 A average, 15 W continuous dissipation
* Constant current, standard waveforms, or custom current profiles
* Battery discharge mode with under/over-voltage cut-off
* Reverse polarity, overcurrent, and programmable over/under-voltage protection
* Ethernet with continuous streaming to the host
* Dimensions: 200 x 100 x 30 mm (7.87 x 3.94 x 1.18 in)
* Weight: 136 g (4.8 oz)

### Connectors

The main external connections of the Energy Profiler Probe are listed below.

| PCB Label | Interface | Description |
|------------|-----------|-------------|
| **CHARGER** | Charger power and interface | Connection to the external charger board, including the charger power path and communication/control interface. |
| **INPUT** | Battery input | XT30 connector used to connect the battery to the Energy Profiler Probe. |
| **OUTPUT** | DUT output | XT30 connector used to connect the Device Under Test (DUT) whose energy consumption is being measured. |
| **5V POWER** | System power supply | Barrel connector providing the 5 V supply required to power the Energy Profiler Probe electronics. |
| **RJ45** | Ethernet | Ethernet connection used for communication between the Energy Profiler Probe and the host computer. |
| **J9** | DUT profiling interface | Interface used for profiling the energy consumption of the Device Under Test. |

### Status Indicators

Several on-board LEDs provide direct visual feedback about the operating state of the Energy Profiler Probe and its protection circuitry.

| PCB Label | Indicator | Description |
|------------|-----------|-------------|
| **BAT DISABLE** | Battery disabled | Indicates that the battery is disconnected from the corresponding power path. |
| **SINK DISABLE** | Current sink disabled | Indicates that the programmable current sink is not active. |
| **ACQUISITION** | Acquisition status | Blinks while measurement acquisition is running. |
| **OVERVOLTAGE** | Overvoltage protection | Indicates that the overvoltage protection has been triggered. |
| **UNDERVOLTAGE** | Undervoltage protection | Indicates that the undervoltage protection has been triggered. |
| **OVERCURRENT** | Overcurrent protection | Indicates that the overcurrent protection has been triggered. |
| **SYSTEM IDENTIFICATION** | System status RGB LED | RGB LED used to indicate the current operating state of the Energy Profiler Probe. |

### Jumper Selection

The board provides several hardware-selection jumpers that are useful during normal operation, calibration, and testing. The default position for each jumper is indicated below.

| PCB Label | Selection | Options | Description |
|------------|-----------|---------|-------------|
| **J11** | Overvoltage Selection | **DAC (default)** / 12 V | Selects the reference used by the overvoltage protection circuit. In the default configuration, the programmable DAC output defines the overvoltage threshold. The alternative position selects the fixed 12 V reference. |
| **J12** | Voltage Input Selection | **Battery (default)** / Voltage Reference | Selects the voltage source connected to the voltage measurement path. Battery voltage is used during normal operation, while the voltage-reference input is intended primarily for calibration. |
| **J10** | Current Sink Voltage Selection | **Non-compensated (default)** / Compensated | Selects whether the current-sink control uses the DAC output directly or the offset-compensated signal. Since a zero DAC code does not result in exactly 0 A sink current, the compensated path can be selected to correct this offset using the on-board potentiometer. |


---
# Repository Structure

The firmware for the Energy Profiler Probe lives under `Source/ADFirmware`. It is a dual-core STM32H7 project; the application firmware runs on the Cortex-M7 core (`CM7`). The part most relevant for development is `Source/ADFirmware/CM7/Core`, organized as follows:

| Path | Description |
|------|-------------|
| `Application/Src` | Application entry point and top-level startup — system/service initialization and the main application flow. |
| `Configuration` | **Application Configuration** — central, compile-time configuration of the whole firmware (see below). |
| `Drivers/Platform` | Platform (MCU peripheral) driver layer — hardware abstraction for GPIO, analog input (ADC), analog output (DAC), timers, UART, etc. |
| `HAL` | STMicroelectronics STM32H7 HAL layer. |
| `Middlewares/Services` | Firmware services that implement the device functionality (see below). |
| `Startup` | Startup code (reset handler, vector table, C runtime initialization). |

## Application Configuration (`Core/Configuration`)

This folder holds the central configuration headers included across the firmware. It is the first place to look when tuning the build:

| File | Description |
|------|-------------|
| `globalConfig.h` | Main application configuration. Every service and driver is enabled/disabled and parametrized here through `CONF_<MODULE>_*` macros — e.g. enabling a service, task priorities and stack sizes, TCP/UDP ports, buffer sizes and counts, and default protection thresholds. |
| `FreeRTOSConfig.h` | FreeRTOS kernel configuration (heap, scheduler, hooks). |
| `lwipopts.h` | lwIP TCP/IP stack options (memory, enabled protocols, keepalive). |
| `stm32h7xx_hal_conf.h` | STM32 HAL module selection and configuration. |
| `main.h` | Common board/pin definitions shared across the project. |

## Services (`Core/Middlewares/Services`)

Each service encapsulates one area of device functionality and typically runs as its own FreeRTOS task:

| Service | Description |
|---------|-------------|
| `System` | System supervision, RGB status indication, link-status indication, error reporting, device name. |
| `Control` | TCP control link and command dispatch, plus status links to the host. |
| `Network` | Ethernet / lwIP bring-up and PHY link monitoring. |
| `SamplesStream` | High-speed sample streaming to the host over UDP. |
| `Load` | Programmable load / current-sink and DAC control. |
| `DPControl` | Discharge-profile control and hardware protection (under/over-voltage, over-current) monitoring. |
| `Configuration` | Persistent run-time parameters stored in on-board non-volatile memory. |
| `ED` | Energy Debugger — firmware-synchronized energy points. |
| `Charger` | Interface to the external charger board. |
| `FSystem` | File-system abstraction (littlefs). |
| `Logging` | Debug logging over UART. |
| `EezDib` | EEZ DIB integration. |

> **Note:** distinguish the **Application Configuration** (`Core/Configuration`, compile-time, mainly `globalConfig.h`) from the **Configuration service** (`Core/Middlewares/Services/Configuration`, run-time parameters persisted in non-volatile memory).

---
# Import and build project

The EPP firmware uses a **CMake** build system together with the **GNU Arm Embedded** toolchain (`arm-none-eabi-gcc`). The CMake project is located in `Source/ADFirmware` and can be built either directly from the command line or by importing it into STM32CubeIDE. Both approaches produce the same output.

A single build configuration produces **two firmware images**:

| Target | `CONF_BRINGUP_ENABLE` | Purpose |
|--------|:---------------------:|---------|
| `ADFirmware_CM7` | `0` | Main Energy Profiler Probe firmware |
| `ADFirmware_CM7_bringup` | `1` | Hardware bring-up / production-test firmware |

The main firmware version (`FW_VERSION`) and the bring-up firmware version (`BRINGUP_VERSION`) are **mandatory** build parameters. They are supplied by the CMake presets (and can be overridden on the command line) and are propagated into the generated `version.h` header.

## Build from binary

### Prerequisites

| Tool | Version | Notes |
|------|---------|-------|
| CMake | ≥ 3.22 | |
| GNU Arm Embedded (`arm-none-eabi-gcc`) | **≥ 13** (14.x recommended) | GCC ≤ 12 is not supported. The toolchain bundled with STM32CubeIDE works. |
| GNU Make *(default)* or Ninja | — | Build driver; `make` is preinstalled on most Linux systems. |

The `arm-none-eabi-gcc` toolchain must be on your `PATH`. If you use the copy bundled with STM32CubeIDE, it is located under:

```
<STM32CubeIDE>/plugins/com.st.stm32cube.ide.mcu.externaltools.gnu-tools-for-stm32.<version>/tools/bin
```

### Configure and build

From the firmware root (`Source/ADFirmware`):

```bash
cmake --preset Debug          # or: cmake --preset Release
cmake --build --preset Debug
```

The presets use the `Unix Makefiles` generator and build in parallel. To build a single image, or to override the versions:

```bash
# Build only one image
cmake --build --preset Debug --target ADFirmware_CM7
cmake --build --preset Debug --target ADFirmware_CM7_bringup

# Override versions (e.g. for a release build)
cmake --preset Release -DFW_VERSION=2.6.0 -DBRINGUP_VERSION=1.0.0
cmake --build --preset Release
```

> The default firmware and bring-up versions are configured in `Source/ADFirmware/CMakePresets.json`.

### Output files

After a successful build, the artifacts are placed in `Source/ADFirmware/build/<Debug|Release>/`:

| File | Description |
|------|-------------|
| `ADFirmware_CM7.elf` / `.bin` / `.hex` / `.map` | Main firmware image |
| `ADFirmware_CM7_bringup.elf` / `.bin` / `.hex` / `.map` | Bring-up firmware image |
| `generated/version.h` | Auto-generated version header (resolved `FW_VERSION` / `BRINGUP_VERSION`) |

## Import and build inside STM32CubeIDE

STM32CubeIDE (2.x or newer, providing the native **STM32 CMake Project** importer) can build the project directly. It bundles a compatible CMake, build driver, and `arm-none-eabi-gcc`, so no additional tools are required.

### Step 1: Install STM32CubeIDE

Download the latest version from [this link](https://www.st.com/en/development-tools/stm32cubeide.html) and install it following the standard STMicroelectronics instructions.

### Step 2: Get the sources

Clone the repository, or download it as a ZIP archive using the green **Code** button on the GitHub page.

![Download project as ZIP](Documentation/img/download-code.png)

### Step 3: Import the CMake project

1. In STM32CubeIDE, open **File → Import…**.
2. Select **STM32 Project → STM32 CMake Project**, then click **Next**.
3. For the project location, browse to **`Source/ADFirmware`** (the folder that contains `CMakeLists.txt` and `CMakePresets.json`).
4. Select the **Debug** (or **Release**) preset and finish the wizard.

### Step 4: Build

Right-click the imported project and choose **Build Project** (or use the hammer icon). STM32CubeIDE builds **both** targets using its bundled toolchain.

The resulting `.elf`, `.bin`, and `.hex` files appear under `build/Debug/` (or `build/Release/`).

> To build in parallel, enable **Project → Properties → C/C++ Build → Behavior → Enable parallel build**.

### Step 5: Run and debug

Create an **STM32 C/C++ Application** debug configuration, set the **C/C++ Application** field to the desired image (`build/Debug/ADFirmware_CM7.elf` or `ADFirmware_CM7_bringup.elf`), select your ST-LINK, and start the session to flash and debug the board.

---
# Contributor guide

## Step 1:  Fork the Repository

To start contributing, fork the main repository to your own GitHub account:

1. Navigate to the repository you want to contribute to.
2. Click the **Fork** button in the upper-right corner. *(This is an example for `OpenEPT/FEPLib` repo.)*
![Fork](Documentation/img/fork.png)
3. This will create a copy of the repository under your GitHub account.

## Step 2: Clone the Forked Repository

Once the repository is forked, clone it to your local machine:

```bash
# Replace <your-username> with your GitHub username
git clone https://github.com/<your-username>/<repository-name>.git
cd <repository-name>
```

## Step 3: Create a New Branch

Before making changes, create a new branch based on the type of contribution:
- For new features, name the branch `feature/<name>`.
- For bug fixes, name the branch `bug/<name>`.

To create a branch:

```bash
# Replace <branch-name> with your branch name
# Example for a feature: feature/apard32690_lib
# Example for a bug fix: bug/fix_esp12e_lib
git checkout -b <branch-name>
```
## Step 4: Make your changes

Make the necessary changes to your branch. Test thoroughly to ensure your contribution does not introduce new issues.

Before any changes, please read developer [Documentation](#documentation)

## Step 5: Commit your changes

Once your changes are ready, stage and commit them:

```bash
git add .
# Write a descriptive commit message
git commit -m "Description of the changes made"
```
## Step 6: Push Your Changes to Your Fork

Push the changes to your forked repository:

```bash
# Push the branch to your fork
git push origin <branch-name>
```
## Step 7: Create a Pull Request
1. Navigate to your forked repository on GitHub.
2. Switch to the branch you just pushed.
3. Click the **Compare & pull request** button.
![PullRequest](Documentation/img/pull-request.png)
4. Ensure the base repository is set to the main/master repository and the base branch is `main
5. Provide a descriptive title and detailed description for your pull request.
6. Add appropriate reviewers
7. Submit the pull request.

## Step 8: Collaborate on the Review Process

Once the pull request is submitted:
1. Wait for project maintainers to review your changes.
2. Address any feedback provided by making additional commits to your branch.
3. Once approved, the maintainers will merge your changes.

## Step 9: Sync with the Main Repository

After your changes are merged, keep your fork updated with the main repository to avoid conflicts:
```bash
git remote add upstream https://github.com/<original-owner>/<repository-name>.git
git fetch upstream
git checkout main
git merge upstream/main
```
---
# Documentation

For detailed developer instructions and additional materials, please see the Documentation->Software under [Materials](https://www.openept.net/pages/materials) on the offical project website.

---
# Acknowledgments
[![NLNet](https://nlnet.nl/image/logo_nlnet.svg )](https://nlnet.nl/)
