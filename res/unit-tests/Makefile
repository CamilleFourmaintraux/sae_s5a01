# Toolchain to use

ifeq ($(shell uname), Darwin)
	TOOLCHAIN=riscv64-elf
else
	TOOLCHAIN=riscv64-unknown-elf
endif

EMULATOR_BIN=../../target/release/rivemul
# Commandline to use to build the emulator
BUILD_EMULATOR ?= cargo build --bin rivemul
# Commandline to use to run the emulator
EMULATOR ?= $(EMULATOR_BIN)

CC = $(TOOLCHAIN)-gcc
AS = $(TOOLCHAIN)-as
OBJCOPY = $(TOOLCHAIN)-objcopy



ARCH ?= rv32i
ABI ?= ilp32

# Compile and link flags
#CFLAGS  = -ffreestanding
CFLAGS += -march=$(ARCH)
CFLAGS += -mabi=$(ABI)
CFLAGS += -ffreestanding
CFLAGS += -I.

ASFLAGS = $(CFLAGS)

LDFLAGS = -Wl,-T,$(LINK_SCRIPT)
LDFLAGS += -nostartfiles
LDFLAGS += -nostdlib
LDFLAGS += -march=$(ARCH)
LDFLAGS += -mabi=$(ABI)


OBJCOPY += -S
OBJCOPY += -O binary

ifeq ($(ARCH), rv32i)
	S_FILES=$(wildcard rv32ui/*.S)
else
	S_FILES=$(wildcard rv32ui/*.S rv32um/*.S)
endif


ELF_FILES=$(S_FILES:.S=.elf)
BIN_FILES=$(S_FILES:.S=.bin)

LINK_SCRIPT=link.ld

.PHONY: all
all: $(BIN_FILES)

.PRECIOUS: %.elf
%.elf: %.S $(LINK_SCRIPT) riscv_test.h test_macros.h
	$(CC) $(CFLAGS) -o $@ $(LDFLAGS) $<

%.bin: %.elf
	$(OBJCOPY) $< $@



.PHONY: test
test: $(BIN_FILES)
	$(BUILD_EMULATOR) || exit 1
	for test_file in $(BIN_FILES); do $(EMULATOR) $$test_file || exit 1 ; done

.PHONY: clean
clean:
	$(RM) $(BIN_FILES)
	$(RM) $(ELF_FILES)
