# SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
# SPDX-License-Identifier: GPL-3.0-only
#
# Makefile: Genesis build system
# Targets: build run debug clean
# Variables: ARCH=(rv32|rv64) PLATFORM=(qemu_virt|generic) MODE=(sbi|baremetal)

ARCH     ?= rv64
PLATFORM ?= qemu_virt
MODE     ?= baremetal

ifeq ($(ARCH),rv64)
    CROSS   := riscv64-elf-
    MARCH   := rv64gc_zicsr
    MABI    := lp64d
    LDSCRIPT := linker/rv64.ld
    QEMU    := qemu-system-riscv64
    QEMU_CPU := rv64
    BOOT_SRC := arch/rv64/boot.S
    ARCH_INC := arch/rv64
else ifeq ($(ARCH),rv32)
    CROSS   := riscv64-elf-
    MARCH   := rv32ima_zicsr
    MABI    := ilp32
    LDSCRIPT := linker/rv32.ld
    QEMU    := qemu-system-riscv32
    QEMU_CPU := rv32
    BOOT_SRC := arch/rv32/boot.S
    ARCH_INC := arch/rv32
else
    $(error Unsupported ARCH: $(ARCH). Use rv32 or rv64)
endif

CC  := $(CROSS)gcc
LD  := $(CROSS)ld
OC  := $(CROSS)objcopy
OD  := $(CROSS)objdump
SZ  := $(CROSS)size

BUILD_DIR := build/$(ARCH)-$(PLATFORM)-$(MODE)
TARGET    := $(BUILD_DIR)/genesis.elf
BIN       := $(BUILD_DIR)/genesis.bin

CFLAGS := \
    -march=$(MARCH) \
    -mabi=$(MABI) \
    -mcmodel=medany \
    -ffreestanding \
    -fno-builtin \
    -fno-stack-protector \
    -fno-pic \
    -nostdlib \
    -Wall \
    -Wextra \
    -Werror \
    -std=gnu99 \
    -g \
    -O2

INCLUDES := \
    -Iinclude \
    -I$(ARCH_INC) \
    -Iplatform/$(PLATFORM) \
    -Ihal \
    -Isbi \
    -Icore

ifeq ($(MODE),sbi)
    CFLAGS += -DGENESIS_MODE_SBI
else
    CFLAGS += -DGENESIS_MODE_BAREMETAL
endif

CFLAGS += -DGENESIS_PLATFORM_$(shell echo $(PLATFORM) | tr a-z A-Z)

# Debug builds enable assertions and verbose logging
ifeq ($(DEBUG),1)
    CFLAGS += -DGENESIS_ASSERTIONS -DLOG_LEVEL=0 -O0
endif

ASFLAGS := $(CFLAGS)

LDFLAGS := \
    -T $(LDSCRIPT) \
    -nostdlib \
    --no-relax

C_SOURCES := \
    core/main.c \
    core/log.c \
    core/panic.c \
    hal/uart.c \
    hal/timer.c \
    platform/$(PLATFORM)/platform.c

ifeq ($(MODE),sbi)
    C_SOURCES += sbi/sbi.c
endif

ASM_SOURCES := $(BOOT_SRC)

C_OBJS   := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
ASM_OBJS := $(patsubst %.S,$(BUILD_DIR)/%.o,$(ASM_SOURCES))
ALL_OBJS := $(ASM_OBJS) $(C_OBJS)

QEMU_MACHINE := virt
QEMU_FLAGS := \
    -machine $(QEMU_MACHINE) \
    -cpu $(QEMU_CPU) \
    -m 128M \
    -nographic \
    -bios none \
    -kernel $(TARGET)

.PHONY: all build run debug clean size disasm

all: build

build: $(TARGET) $(BIN)
	@echo "  BUILT  $(TARGET)"
	@$(SZ) $(TARGET)

$(TARGET): $(ALL_OBJS)
	@mkdir -p $(@D)
	@echo "  LD     $@"
	@$(LD) $(LDFLAGS) -o $@ $^

$(BIN): $(TARGET)
	@echo "  OBJCOPY $@"
	@$(OC) -O binary $< $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(@D)
	@echo "  CC     $<"
	@$(CC) $(CFLAGS) $(INCLUDES) -c -o $@ $<

$(BUILD_DIR)/%.o: %.S
	@mkdir -p $(@D)
	@echo "  AS     $<"
	@$(CC) $(ASFLAGS) $(INCLUDES) -c -o $@ $<

run: build
	@echo "  QEMU   $(ARCH) / $(PLATFORM) / $(MODE)"
	@echo "  (press Ctrl-A X to exit QEMU)"
	$(QEMU) $(QEMU_FLAGS)

# Starts QEMU in debug mode and prints GDB connection instructions.
# In a second terminal: riscv64-unknown-elf-gdb build/.../genesis.elf
#   then inside GDB: target remote :1234
debug: build
	@echo ""
	@echo "  GDB server will listen on port 1234."
	@echo "  In another terminal run:"
	@echo "    riscv64-elf-gdb $(TARGET)"
	@echo "  Then inside GDB:"
	@echo "    target remote :1234"
	@echo "    break genesis_main"
	@echo "    continue"
	@echo ""
	$(QEMU) $(QEMU_FLAGS) -s -S

size: build
	$(SZ) $(TARGET)

disasm: build
	$(OD) -d -S $(TARGET) | less

clean:
	@rm -rf build/
	@echo "  CLEAN  build/"
