# 
#   COMPILERS / TOOLS
# 
ASM       = nasm
CC        = gcc
LD        = ld
ISO_GEN   = genisoimage
QEMU      = qemu-system-i386

# 
#   DIRECTORIES
# 
SRC_DIR   = source
BUILD_DIR = build
ISO_DIR   = iso
GRUB_DIR  = $(ISO_DIR)/boot/grub

# Ensure build directory exists
$(shell mkdir -p $(BUILD_DIR))

# 
#   OUTPUT
# 
KERNEL    = $(ISO_DIR)/boot/kernel.elf
ISO_FILE  = os.iso
LOG_FILE  = logQ.txt

# 
#   FLAGS
# 
CFLAGS  = -m32 -ffreestanding -nostdlib -nostartfiles -nodefaultlibs \
          -fno-builtin -fno-stack-protector -Wall -Wextra -Werror -c

ASFLAGS = -f elf
LDFLAGS = -T $(SRC_DIR)/link.ld -melf_i386

# 
#   OBJECTS (in build directory)
# 
OBJECTS = \
    $(BUILD_DIR)/loader.o \
    $(BUILD_DIR)/kernel.o \
    $(BUILD_DIR)/framebuffer.o \
    $(BUILD_DIR)/io.o \
    $(BUILD_DIR)/pic.o \
    $(BUILD_DIR)/keyboard.o \
    $(BUILD_DIR)/interrupts.o \
    $(BUILD_DIR)/interrupt_handlers.o \
    $(BUILD_DIR)/interrupt_asm.o \
    $(BUILD_DIR)/hardware_interrupt_enabler.o

# 
#   PHONY TARGETS
# 
.PHONY: all clean run run-curses

# 
#   DEFAULT TARGETS
# 
all: $(KERNEL) $(ISO_FILE)

# Link kernel from build objects
$(KERNEL): $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $(KERNEL)

# 
#   BUILD ISO
# 
$(ISO_FILE): $(KERNEL) $(GRUB_DIR)/menu.lst
	$(ISO_GEN) -R -b boot/grub/stage2_eltorito -no-emul-boot \
	    -boot-load-size 4 -A os -input-charset utf8 -quiet \
	    -boot-info-table -o $(ISO_FILE) $(ISO_DIR)

# 
#   COMPILATION RULES
# 
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.s
	$(ASM) $(ASFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	$(ASM) $(ASFLAGS) $< -o $@

# 
#   RUN IN QEMU (GUI MODE - REAL SCANCODES)
# 
run: $(ISO_FILE)
	$(QEMU) -display sdl -boot d -cdrom $(ISO_FILE) -m 32

run-log: $(ISO_FILE)
	$(QEMU) -display sdl -boot d -cdrom $(ISO_FILE) -m 32 -d cpu -D $(LOG_FILE)

# 
#   OPTIONAL CURSES MODE (NO KEYBOARD SCANCODES)
# 
run-curses: $(ISO_FILE)
	$(QEMU) -curses -monitor telnet::75454,server,nowait \
	-serial mon:stdio -boot d -cdrom $(ISO_FILE) -m 32 \
	-d cpu -D $(LOG_FILE)

# 
#   CLEAN
# 
clean:
	rm -f $(BUILD_DIR)/*.o $(KERNEL) $(ISO_FILE) $(LOG_FILE)
