# Project Name
TARGET = WeAct_Blink

# Sources
CPP_SOURCES = main.cpp

# Library Locations
LIBDAISY_DIR = ../../

# Core location, and generic Makefile.
SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core

# Board Specific Configuration for WeAct Mini Core H743
# - Define DAISY_WEACT to enable 25MHz HSE and 480MHz PLL settings
# - Use the custom linker script for 2MB Internal Flash
C_DEFS += -DDAISY_WEACT
LDSCRIPT = $(LIBDAISY_DIR)/core/STM32H743VITX_FLASH.ld
MCU = -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard

# Override default app type (since we are not using the daisy bootloader/qspi layout)
# We just want a standard Flash link.
APP_TYPE = FLASH

include $(SYSTEM_FILES_DIR)/Makefile
