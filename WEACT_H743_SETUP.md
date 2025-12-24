# Setup Guide for WeAct Mini Core (STM32H743VIT6)

This board is a low-cost alternative to the official Daisy Seed, but comes with a different STM32 chip (H743VIT6 instead of H750IB) and 2MB of internal Flash memory. This port allows running libDaisy projects directly from the internal flash without needing the custom Daisy Bootloader or QSPI external flash execution.

## Hardware Setup

### Pinout Mapping

| Function | Daisy Pin | WeAct Pin | Note |
| :--- | :--- | :--- | :--- |
| **User LED** | User LED | **PE3** | Active Low. **Note:** PE3 is also SAI1_RX (Audio Input). Conflicts if using Audio Input. |
| **Audio MCLK** | 11 | **PE2** | SAI1_MCLK_A |
| **Audio SCK** | 28 | **PE5** | SAI1_SCK_A |
| **Audio FS** | 27 | **PE4** | SAI1_FS_A |
| **Audio TX** | 26 | **PE6** | SAI1_SD_A (Daisy Out -> DAC) |
| **Audio RX** | 25 | **PE3** | SAI1_SD_B (Daisy In <- ADC) |
| **Button** | Switch | **PC13** | Active Low |

**Note on LED/Audio Conflict:** The WeAct board uses PE3 for the onboard LED. This pin is also the required pin for SAI1 Block B (Audio Input).
- If you use Audio Input, the LED will flash rapidly with the audio signal.
- If you don't need Audio Input, you can use the LED normally.

### Audio DAC/ADC Connection
To use audio, connect your I2S/SAI codec (PCM5102, PCM1808, or WM8731) to the pins listed above.
- **MCLK**: PE2
- **SCK/BCLK**: PE5
- **FS/LRCK**: PE4
- **DIN (DAC)**: PE6
- **DOUT (ADC)**: PE3

## Building Projects

To compile a project for the WeAct Mini Core:

1.  Use the `DaisyWeAct` class instead of `DaisySeed`.
    ```cpp
    #include "daisy_weact.h"
    DaisyWeAct hw;
    ```

2.  Configure your `Makefile` to define `DAISY_WEACT` and use the correct Linker Script.

    ```makefile
    # ... inside your Makefile ...

    # Board Specific Configuration
    C_DEFS += -DDAISY_WEACT
    LDSCRIPT = $(LIBDAISY_DIR)/core/STM32H743VITX_FLASH.ld

    # Important: H743 has Cortex-M7 with FPU
    MCU = -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard

    # Override APP_TYPE to generic FLASH since we don't use the Daisy Bootloader
    APP_TYPE = FLASH

    include $(SYSTEM_FILES_DIR)/Makefile
    ```

## Flashing

Since we are not using the Daisy Bootloader, you can flash the board using standard STM32 tools.

### Option 1: DFU (USB)
The STM32H743 has a built-in ROM bootloader.
1.  Connect the board to USB.
2.  Hold the **BOOT0** button.
3.  Press and release **NRST** (Reset).
4.  Release **BOOT0**.
5.  Run:
    ```bash
    make program-dfu
    ```
    (Ensure `dfu-util` is installed).

### Option 2: ST-Link
Connect an ST-Link V2/V3 to the SWD header (GND, CLK, DIO, 3.3V).
Run:
```bash
make program
```
(Requires OpenOCD configured for ST-Link).
