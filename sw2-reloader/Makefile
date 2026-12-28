DEVKITPRO ?= /opt/devkitpro
LIBOUNCE := $(DEVKITPRO)/libounce
include $(LIBOUNCE)/switch2_cpu.mk

PREFIX := $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-
TARGET := Ultrahand-Reload
OUT := build
ICON := ../external/nx-ovlreloader/icon.jpg

ARCH := $(SWITCH2_CPU) -mtp=soft -fPIE
CFLAGS := $(ARCH) -std=gnu11 -O2 -Wall -Wextra -Werror -ffunction-sections -fdata-sections -D__SWITCH__ -D__SWITCH2__ -I$(LIBOUNCE)/include
LDFLAGS := $(ARCH) -specs=$(LIBOUNCE)/switch.specs -Wl,--gc-sections
LIBS := -L$(LIBOUNCE)/lib -lnx

all: $(OUT)/$(TARGET).nro

$(OUT):
	mkdir -p $@

$(OUT)/main.o: main.c | $(OUT)
	$(PREFIX)gcc $(CFLAGS) -c $< -o $@

$(OUT)/$(TARGET).elf: $(OUT)/main.o
	$(PREFIX)gcc $(LDFLAGS) $< $(LIBS) -o $@

$(OUT)/$(TARGET).nacp: Makefile | $(OUT)
	$(DEVKITPRO)/tools/bin/nacptool --create "Ultrahand Reload" "ppkantorski" "1.0.0-sw2" $@

$(OUT)/$(TARGET).nro: $(OUT)/$(TARGET).elf $(OUT)/$(TARGET).nacp
	$(DEVKITPRO)/tools/bin/elf2nro $< $@ --nacp=$(OUT)/$(TARGET).nacp --icon=$(ICON)

clean:
	rm -rf $(OUT)
