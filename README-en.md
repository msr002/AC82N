# fw-AC82N_GP-MCU_SDK

<div align="center">

**Generic MCU SDK Firmware for JL AC82N Series SoCs**

[中文](./README.md) · [Documentation](https://doc.zh-jieli.com/AC82/zh-cn/master/index.html) · [Release History](https://doc.zh-jieli.com/AC82/zh-cn/master/other/version/index.html) · [Report Issues](https://gitee.com/Jieli-Tech/AC82N/issues)

</div>

---

## Table of Contents

- [1. Overview](#1-overview)
- [2. Supported Chips &amp; Platforms](#2-supported-chips--platforms)
- [3. Environment Setup](#3-environment-setup)
- [4. Quick Start](#4-quick-start)
- [5. Project Structure](#5-project-structure)
- [6. Application &amp; Examples](#6-application--examples)
- [7. Build Guide](#7-build-guide)
- [8. Flashing &amp; Upgrading](#8-flashing--upgrading)
- [9. Configuration](#9-configuration)
- [10. FAQ](#10-faq)
- [11. Community &amp; Support](#11-community--support)
- [12. Disclaimer](#12-disclaimer)

---

## 1. Overview

`fw-AC82N_GP-MCU_SDK` is Jieli Technology's generic MCU SDK development package for the AC82N series of SoCs. The AC82N series is a **non-Bluetooth** general-purpose MCU SoC targeting the following application scenarios:

| Application Type | Typical Products |
|-----------------|-----------------|
| **High-Precision Measurement** | Body fat scales, sensor acquisition, precision instrumentation, blood pressure monitors, ear thermometers |
| **Low-Power Products** | Battery-powered devices, portable instruments, RTC alarm wake-up applications |

### Key Features

- **24-bit high-precision HADC**: Effective resolution up to 19 bits
- **High-speed SARADC**: Sampling rate up to 1 Msps
- **Ultra-low-power processor**: Ideal for battery-operated scenarios
- **Low-power RTC**: Supports alarm and wake-up
- **Rich on-chip peripherals**: HADC, SARADC, I2C, SPI, MCPWM, UART, USB, touch keys, and more
- **APA audio playback support**

This repository contains SDK release source code and example projects. It must be used with the corresponding pre-built library files (`lib.a`) for compilation.

---

## 2. Supported Chips &amp; Platforms

### 2.1 SoC Series

| Platform | Chip Models | Application Domains |
|---------|------------|------|---------------------|
| **cd09** | AC822B / AC823B / AC825A / AC826B | High-precision measurement / Low-power products |

> Chip models, datasheets, and schematics are available at: [doc/hardware](https://gitee.com/Jieli-Tech/AC82N/tree/master/doc/%E5%8E%9F%E7%90%86%E5%9B%BE&%E7%A1%AC%E4%BB%B6%E8%B5%84%E6%96%99)

---

## 3. Environment Setup

### 3.1 Prerequisites

| OS | Notes |
|----|-------|
| **Windows** | ✅ Recommended: use Code::Blocks IDE for building |
| **Linux** | ✅ Command-line Makefile build supported |
| **macOS** | ⚠️ Cross-compilation toolchain must be configured manually |

### 3.2 Install the Toolchain

1. Download and install the **JL Toolchain**: [Download Link](https://doc.zh-jieli.com/Tools/zh-cn/dev_tools/dev_env/index.html)
2. Linux users can download from: [pkgman.jieliapp.com](http://pkgman.jieliapp.com/doc/all)
   - Extract to `/opt/jieli`
   - Verify that `/opt/jieli/pi32/bin/clang` exists
3. Verify the installation:

```bash
clang --version
```

### 3.3 Install Flashing Tools

| Tool | Purpose | How to Get |
|------|---------|-----------|
| **USB Updater** | Flash firmware to target board | [Apply](https://item.taobao.com/item.htm?id=620295020803) · [Docs](https://doc.zh-jieli.com/Tools/zh-cn/dev_tools/forced_upgrade/index.html) |
| **Production Burner** | Mass production / bare chip programming | **Via Distributor** · [Docs](https://doc.zh-jieli.com/Tools/zh-cn/mass_prod_tools/burner_1tuo2/index.html) |

---

## 4. Quick Start

### 4.1 Clone the Repository

```bash
git clone https://gitee.com/Jieli-Tech/AC82N.git
cd AC82N/sdk
```

### 4.2 Project Entry Points

The AC82N SDK includes a unified GP MCU application project:

```
sdk/
├── apps/gp_mcu/          # GP MCU main application entry
├── cpu/demo/             # Peripheral example code
│   ├── hadc_demo.c       # High-precision ADC example
│   ├── gpadc_demo.c      # General-purpose ADC example
│   ├── uart_demo.c       # UART example
│   ├── spi_demo.c        # SPI example
│   ├── iic_demo.c        # I2C example
│   ├── mcpwm_demo.c      # MCPWM example
│   ├── rtc_demo.c        # RTC example
│   ├── gptimer_demo.c    # General-purpose timer example
│   └── ...
└── AC82N_gp_mcu.cbp      # Code::Blocks project file
```

### 4.3 Build and Flash

**Option 1: Code::Blocks (recommended for Windows)**

1. Double-click `AC82N_gp_mcu.cbp` to open the project
2. Click **Build → Build** (Ctrl+F9)
3. Use the USB Updater to flash the generated firmware file

**Option 2: Makefile (command line)**

```bash
# Windows: double-click tools/make_prompt.bat to open the build shell

# Linux/macOS: run from SDK root directory
make all -j`nproc`
```

> **Tip**: After a successful build, `cpu/cd09/tools/sdk.elf` is generated and the download script runs automatically.

**Option 3: VS Code**

Pre-configured VS Code tasks are available. Press `Ctrl+Shift+B` to select the `all` or `clean` build target.

---

## 5. Project Structure

```
fw-AC82N_GP-MCU_SDK/
├── apps/                          # Application layer
│   ├── common/                    # Shared modules (cross-project)
│   │   ├── at_char/               #   AT command handler
│   │   ├── battery/               #   Battery level detection
│   │   ├── cJSON/                 #   JSON parser library
│   │   ├── debug/                 #   Debug utilities
│   │   ├── decode/                #   Decoding module
│   │   ├── device/                #   Peripheral drivers (key, USB device/host)
│   │   ├── eeprom/                #   EEPROM read/write
│   │   ├── font/                  #   Font library
│   │   ├── lcd/                   #   LCD driver
│   │   ├── sin_generator/         #   Sine wave generator
│   │   ├── ui/                    #   UI widgets
│   │   ├── ui_platform/           #   UI platform layer
│   │   └── update/                #   Firmware update
│   └── gp_mcu/                    # GP MCU main application entry
│       └── include/               #   Application headers
├── cpu/                           # CPU-specific code and libraries
│   ├── cd09/                      #   cd09 chip platform
│   │   ├── hadc/                  #     High-precision ADC driver
│   │   ├── liba/                  #     Pre-built libraries (.a)
│   │   ├── power/                 #     Power management
│   │   ├── segment_code_lcd/      #     Segment code LCD driver
│   │   └── tools/                 #     Linker scripts / download scripts
│   ├── components/                #   Common components (IR codec, etc.)
│   ├── demo/                      #   Peripheral example code
│   ├── gpio.c                     #   GPIO driver
│   ├── iic_api.c                  #   I2C hardware interface
│   └── iic_soft.c                 #   Software I2C implementation
├── include_lib/                   # Header files
│   ├── driver/                    #   Driver headers (cpu / device)
│   ├── system/                    #   System headers (device / fs / generic)
│   ├── ui_platform/               #   UI platform headers
│   └── update/                    #   Update module headers
├── tools/                         # Build tools and scripts
│   ├── make_prompt.bat            #   Windows build shell launcher
│   └── utils/                     #   Utilities (make, rm, etc.)
├── UBOOT工程/                     # UBOOT project (standalone build)
├── UI工程/                        # UI project (standalone build)
├── Makefile                       # Top-level Makefile (unified entry point)
├── AC82N_gp_mcu.cbp               # Code::Blocks project file
└── .vscode/                       # VS Code configuration (tasks.json)
```

### 5.1 Key Directories

| Directory | Purpose |
|-----------|---------|
| `apps/gp_mcu/` | **GP MCU main application entry**: application main function, config entry |
| `cpu/demo/` | **Peripheral examples**: ready-to-use HADC/UART/SPI/I2C/MCPWM/RTC examples |
| `cpu/*/liba/` | **Pre-built libraries**: `*.a` static library files |
| `cpu/*/tools/` | **Flashing/linking tools**: download scripts, linker scripts |
| `apps/common/` | **Shared modules**: AT commands, battery detection, USB, UI, etc. |

---

## 6. Application &amp; Examples

### 6.1 GP MCU Application (`apps/gp_mcu/`)

| Item | Description |
|------|-------------|
| **Use Cases** | High-precision measurement, smart control, low-power devices |
| **Key Peripherals** | 24-bit HADC, 1 Msps SARADC, I2C, SPI, MCPWM, UART, USB, touch keys, RTC |
| **Documentation** | [AC82 Developer Guide](https://doc.zh-jieli.com/AC82/zh-cn/master/index.html) |

### 6.2 Peripheral Examples (`cpu/demo/`)

The SDK includes a comprehensive set of peripheral driver examples:

| Example File | Peripheral / Function |
|-------------|----------------------|
| `hadc_demo.c` | 24-bit high-precision ADC |
| `gpadc_demo.c` | General-purpose SARADC |
| `uart_demo.c` | UART communication |
| `spi_demo.c` | SPI communication |
| `iic_demo.c` | I2C communication |
| `mcpwm_demo.c` | MCPWM |
| `rtc_demo.c` | Low-power RTC alarm/wake-up |
| `gptimer_demo.c` | General-purpose timer |
| `segment_code_lcd_demo.c` | Segment code LCD display |
| `sin_generator_demo.c` | Sine wave generator |
| `norflash_demo.c` | NorFlash read/write |
| `voice_demo.c` | APA audio playback |

---

## 7. Build Guide

### 7.1 Build Command Reference

Run these commands from the SDK root directory:

| Target | Chip | Description | Command |
|--------|------|-------------|---------|
| **All** | cd09 | Build and download | `make all` |
| **Clean** | cd09 | Clean build artifacts | `make clean` |
| **Verbose** | cd09 | Show detailed build output | `make all VERBOSE=1` |

### 7.2 Linux Build Notes

```bash
# Increase the file descriptor limit (required for linking)
ulimit -n 8096

# Build from the SDK root
make all -j`nproc`
```

### 7.3 Common Build Errors

| Error Message | Solution |
|--------------|----------|
| `clang: command not found` | Toolchain not installed or not in PATH |
| `Too many open files` | Run `ulimit -n 8096` on Linux |
| `cannot find -lxxx` | Missing `.a` library file; check `cpu/cd09/liba/` |
| `make: command not found` | On Windows, use `tools/make_prompt.bat` to launch the build shell |

---

## 8. Flashing &amp; Upgrading

### 8.1 First-Time Flashing

1. **Connect hardware**: Connect the development board to your PC via USB or UART
2. **Enter programming mode**: Hold the programming button, then reset or re-power the board
3. **Open the USB Updater**: Launch `isd_download.exe`
4. **Select firmware**: Choose the compiled firmware file
5. **Start flashing**: Click the download button and wait for completion

> **Note**: Make sure the USB Updater is properly connected and the target board is in programming mode before flashing.

### 8.2 OTA Upgrade

Supports custom dual-bank OTA firmware upgrade. See: [Update Module Documentation](https://doc.zh-jieli.com/AC82/zh-cn/master/module_example/system/update/index.html)

---

## 9. Configuration

### 9.1 Board Configuration

- **Pin mapping**: UART / SPI / I2C / GPIO pin assignments
- **Peripheral enable**: Enable/disable specific peripheral modules
- **Clock configuration**: CPU frequency, peripheral clock sources

### 9.2 Feature Toggles

Configuration files allow flexible customization of SDK features to reduce firmware size, as well as adjusting function switches and memory settings for each module.

---

## 10. FAQ

### 10.1 Development Workflow

**Q: How do I create my own project?**
A: Start from the existing `apps/gp_mcu/` and `cpu/demo/` examples, then modify the pin and peripheral configuration as needed.

**Q: How do I add support for a new peripheral?**
A: Refer to the example code in `cpu/demo/` and add new driver files following the existing driver framework.

### 10.2 Build Issues

**Q: Windows build fails with `make: command not found`?**
A: Use `tools/make_prompt.bat` to launch the pre-configured build shell. It sets up all environment variables and `make` paths automatically.

**Q: How do I speed up the build?**
A: Use the `-j` flag for parallel builds, e.g., `make all -j4`.

### 10.3 Debugging Tips

- **Serial logs**: Debug logs can be output via UART
- **GPIO debug**: Use unused GPIO pins to output debug waveforms for timing analysis

---

## 11. Community &amp; Support

### Technical Discussion

| Platform | ID/Link | Status |
|----------|---------|--------|
| **DingTalk Group** | `42090002468` | ✅ Open |

### Resources

| Resource | Link |
|----------|------|
| 📖 **Online Documentation** | [doc.zh-jieli.com/AC82](https://doc.zh-jieli.com/AC82/zh-cn/master/index.html) |
| 📺 **AC82N Introduction** | [AC82N Series Resources &amp; Scenarios](https://doc.zh-jieli.com/vue/#/docs/ac82n) |
| 📚 **SDK Release History** | [Version History](https://doc.zh-jieli.com/AC82/zh-cn/master/other/version/index.html) |
| 📄 **Chip Datasheets &amp; Schematics** | [Hardware Resources](https://gitee.com/Jieli-Tech/AC82N/tree/master/doc/%E5%8E%9F%E7%90%86%E5%9B%BE&%E7%A1%AC%E4%BB%B6%E8%B5%84%E6%96%99) |
| 🛒 **Dev Board &amp; Tools Purchase** | [Jieli Official Store](https://shop321455197.taobao.com/) |
| 🐛 **Issue Tracker** | [Gitee Issues](https://gitee.com/Jieli-Tech/AC82N/issues) |

---

## 12. Disclaimer

`fw-AC82N_GP-MCU_SDK` supports development with the AC82N series of SoCs. The AC82N series supports common MCU applications and can be used for development, evaluation, prototyping, and mass production. Refer to the [branch](https://gitee.com/Jieli-Tech/AC82N) for corresponding SDK versions.

---

<div align="center">
  <sub>Copyright © 2024-2025 Zhuhai Jieli Technology Co., Ltd. All rights reserved.</sub>
</div>
