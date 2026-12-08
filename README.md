[![Properties](Documentation/img/logo.png)](https://openept.net)

OpenEPT is an open-source hardware and software platform designed to help engineers measure, analyze, and optimize energy consumption in battery-powered embedded systems. Unlike conventional power analyzers that offer limited functionality and rely on proprietary software, OpenEPT combines energy profiling, programmable load emulation, and battery characterization in a single, fully open-source ecosystem. Its open architecture allows developers to easily extend its capabilities, customize its functionality, and integrate it into automated testing and measurement workflows.

Easy-to-use, low-cost, open-source solution that includes compatible hardware and software sets of tools. This comprehensive solution is designed to fulfill the need for firmware energy profiling, as well as State of Charge (SoC) and State of Health (SoH) algorithm evaluation for real LiPo battery-powered embedded devices.

Official [youtube](https://www.youtube.com/playlist?list=PLTG-EoxvlLos_3Sex3R0yfDCwpDYyRSOo) channel 

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/M4M51XTW8X)

---
# Content
- [Features](#features)
- [Repository Structure](#repository-structure)
- [Building and Running the Energy Profiler Probe Firmware](#building-and-running-the-energy-profiler-probe-firmware)
- [Contributor guide](#contributor-guide)
- [Documentation](#documentation)
- [Acknowledgments](#acknowledgments)


---
# Features

The OpenEPT Energy Profiler Probe (EPP) combines high-speed energy measurement, programmable load control, hardware protection, and device configuration in a single open-source platform.

## Energy Profiler Probe

![OpenEPT Energy Profiler Probe](Documentation/img/openept-front-view-powered-status-leds-lit.png)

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

Main features include:

- Real-time voltage, current, and energy-consumption streaming
- High-speed data acquisition up to **1 MSPS**
- Programmable sampling period
- Programmable load generation and custom current waveform creation
- Programmable **overcurrent, undervoltage, and overvoltage protection thresholds**
- Hardware-based protection detection and latching
- Programmable current-sink control
- On-board non-volatile memory for persistent device configuration
- Dedicated interface for an external battery charger board
- Ethernet interface for measurement streaming and device control
- USB/UART interface for debugging and hardware bring-up
- Dedicated test points for analog and digital signal verification
- Visual indication of power rails, protection events, acquisition state, and system status
- [Graphical User Interface](https://github.com/OpenEPT/GUI) for acquisition, visualization, statistics, calibration, and device configuration
- Fully open-source hardware and firmware

The main connectors, controls, indicators, and test interfaces available on the Energy Profiler Probe are shown below.

![OpenEPT Energy Profiler Probe](Documentation/img/board-frontview.png)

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
# Building and Running the Energy Profiler Probe Firmware

To successfully build and run the EPP firmware, **STM32CubeIDE** must be installed and properly configured with the required dependencies. The following steps guide you through the full setup process.

## Step 1: Download and Install STM32CubeIDE

The latest version of STM32CubeIDE should be downloaded from [this link](https://www.st.com/en/development-tools/stm32cubeide.html).

After downloading, install STM32CubeIDE on your machine by following the standard installation instructions provided by STMicroelectronics.

## Step 2: Clone the Project from the Official GitHub Repository

There are two main methods for downloading the project from the official GitHub repository:

- **Method 1:** Using a Git console, such as **Git Bash**, to clone the repository directly via the command line.
- **Method 2:** Navigate to the repository's GitHub page, click the green **Code** button, and select **Download ZIP**. This will download the project files as a compressed archive.

![Download project as ZIP](Documentation/img/download-code.png)

## Step 3: Import the Project

1. Launch STM32CubeIDE and configure the workspace path.
2. Navigate to **File → Open Projects from File System** (1 and 2 on the figure bellow).

![Import 1](Documentation/img/import-1.png)

When the **Import Project from File System or Archive** window opens, specify the directory where the project is located (in this case, `Source/ADFirmware`).  
To do so, click the **Directory** button (1 in Figure bellow).

![Import 2](Documentation/img/import-2.png)

After clicking **Directory**, the **Browse for Folder** window appears (see Figure bellow).  
Navigate to the `Source/ADFirmware` directory, select it (1 in FIgure bellow), and click **Select Folder** (2 in FIgure bellow).

![Browse](Documentation/img/browse.png)

If the project is successfully detected, the window (Figure bellow) will update to show the discovered project (as in Figure bellow).  
To finalize the import, click the **Finish** button (1 in Figure bellow).

![Import 3](Documentation/img/import-3.png)

Once the project is imported, it will be visible in the **Project Explorer** panel (see Figure bellow).

![Project Explorer](Documentation/img/project-explorer.png)

## Step 4: Configure the Global Path

The `PROJECT_PATH` variable serves as a reference for many relative include paths in the project. Instead of hardcoding absolute paths, the source files and build configurations use this variable to dynamically resolve header and source file locations, improving portability and maintainability.

To define `PROJECT_PATH`:

1. Right-click on the project named **ADFirmware_CM7** in the Project Explorer and select **Properties**.
2. Navigate to **C/C++ Build → Build Variables** (see Figure bellow).

![Properties](Documentation/img/properties.png)

3. Locate the variable `PROJECT_PATH`. Double-click it to open the **Edit Existing Build Variable** dialog (1 in Figure bellow).
4. Click **Browse** (step 1 in Figure bellow), navigate to the `Source/ADFirmware` directory, select it, and click **OK**.

![Path](Documentation/img/path.png)

After clicking **OK**, return to the **Properties** window and click **Apply and Close** to finalize the change.

If the path is set correctly, the include paths under **ADFirmware_CM7 → Includes** will update automatically.  
The folder icon will change from a transparent folder with a yellow warning triangle to a solid blue folder, indicating successful path resolution.

## Step 5: Build, Run, and Start the First Debug Session

Once the project is fully configured:

1. In the Project Explorer, right-click on **ADFirmware_CM7**.
2. It is recommended to perform a **Clean Project** first to remove any previously generated files.
3. After cleaning, right-click again and select **Build Project**. This will compile the project using the defined settings and paths.

If the build is successful, the binary file `ADFirmware_CM7.elf` will appear under **ADFirmware_CM7 → Binaries**.

To run and start debugging:

1. Click on the **bug** icon in the toolbar (step 2 in Figure 5.11).
2. This will start the first debug session, allowing you to flash the firmware onto the target board and begin testing.

![Debug](Documentation/img/debug.png)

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
