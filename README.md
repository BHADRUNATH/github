# STM32F401 Bare-Metal Environmental Data Logger

A bare-metal embedded systems mini project built on the **STM32 Nucleo-64 (`NUCLEO-F401RE` / `MB1136 rev C`)** without STM32 HAL or an RTOS. All peripheral drivers, register definitions, startup code, and linker configuration are written from scratch in C.

## Features
- **Environmental Sensing (`I2C1`):** Reads real-time temperature and barometric pressure from a **BMP280** sensor.
- **Local Display (`I2C1`):** Displays live readings on an **SSD1306** monochrome OLED sharing the same I2C bus.
- **Serial Telemetry & CLI (`USART2`):** Streams comma-separated data over the onboard ST-Link Virtual COM Port at **115200 baud** and supports commands (`STAT`, `RST`).
- **Periodic Sampling (`TIM2`):** Uses a hardware timer for consistent measurement intervals.
- **User Input & Status (`EXTI13` / `GPIO`):** Handles the onboard blue `USER` button (`B1`) via external interrupt and drives the onboard green status LED (`LD2`).
- **Reliability (`IWDG`):** Includes an Independent Watchdog timer to reset the microcontroller automatically if firmware or the I2C bus hangs.

## Hardware Required
- **Microcontroller Board:** STM32 Nucleo-64 (`NUCLEO-F401RE`, `MB1136 rev C`) with built-in ST-Link/V2-1
- **Sensor:** BMP280 barometric pressure and temperature sensor module
- **Display:** 4-pin SSD1306 I2C OLED display module
- **Cable & Prototyping:** Mini-USB cable (Type-A to Mini-B), solderless breadboard, and jumper wires

## Pin Mapping (NUCLEO-F401RE)

| Signal | Nucleo-64 Pin | Connection / Notes |
|---|---|---|
| **3.3V Power** | `3V3` (`POWER` header) | BMP280 `VCC` and OLED `VCC` |
| **Ground** | `GND` (`POWER` header) | BMP280 `GND` and OLED `GND` |
| **I2C1 SCL** | `PB8` (`SCL/D15`) | BMP280 `SCL` and OLED `SCK` / `SCL` (AF4, open-drain) |
| **I2C1 SDA** | `PB9` (`SDA/D14`) | BMP280 `SDA` and OLED `SDA` (AF4, open-drain) |
| **USART2 TX / RX** | `PA2` / `PA3` | Connected internally to ST-Link Virtual COM Port |
| **Status LED (`LD2`)** | `PA5` | Onboard green LED (active-high) |
| **User Button (`B1`)** | `PC13` | Onboard blue button (`EXTI13`, IRQ 40, falling edge) |

> **6-pin BMP280 note:** Connect `CSB` to `3V3` to select I2C mode, and `SDO` to `GND` for I2C address `0x76` (or `3V3` for `0x77`).

## Project Structure

```text
stm32f401project/
├── stm32f401.ld
├── Drivers/
│   ├── inc/        # Driver headers (RCC, GPIO, I2C, USART, TIM2, IWDG, BMP280, SSD1306)
│   └── src/        # Bare-metal driver implementations
├── Inc/
│   └── stm32f401xx.h
├── Src/
│   └── main.c
└── Startup/
    └── startup_stm32f401.c
```

## Build & Run (STM32CubeIDE)
1. Import `stm32f401project` into **STM32CubeIDE**.
2. Confirm both jumpers on **`CN2`** (`ST-LINK` / `NUCLEO`) are installed and connect the board via a data-capable **Mini-USB** cable to **`CN1`**.
3. Click **Project → Build Project** to compile with `arm-none-eabi-gcc`.
4. Click **Run → Run** to flash the firmware via the onboard ST-Link/V2-1.
5. Open a serial terminal (**PuTTY**), choose **Serial**, select the **STMicroelectronics STLink Virtual COM Port**, and set the speed to **115200** baud to view live readings and enter CLI commands (`STAT`, `RST`).

## Memory Configuration (`NUCLEO-F401RE`)
- **Flash:** 512 KB starting at `0x08000000`
- **SRAM:** 96 KB starting at `0x20000000`

## Author
Bhadrunath PR
