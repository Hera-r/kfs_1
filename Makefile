SRC_DIR    = src
BOOT_DIR   = boot
BUILD_DIR  = build
ISO_DIR    = iso
GRUB_DIR   = $(ISO_DIR)/boot/grub

SRCS       = kernel_main.c
OBJS       = $(SRCS:%.c=$(BUILD_DIR)/%.o)
ASM_OBJ    = $(BUILD_DIR)/boot.o
NAME       = $(BUILD_DIR)/kernel.bin
ISO_NAME   = myos.iso

CC         = gcc
LD         = ld
NASM       = nasm
RM         = rm -f
MKDIR      = mkdir -p

CFLAGS     = -Wall -Wextra -Werror -m32 -ffreestanding -fno-builtin -fno-stack-protector -fno-exceptions -nostdlib -nodefaultlibs
LDFLAGS    = -m elf_i386 -T linker.ld


all: $(ISO_NAME)

# img ISO bootable
$(ISO_NAME): $(NAME)
	$(MKDIR) $(GRUB_DIR)
	cp $(NAME) $(ISO_DIR)/boot/kernel.bin
	cp grub.cfg $(GRUB_DIR)
	grub-mkrescue -o $(ISO_NAME) $(ISO_DIR)

# Linker kernel
$(NAME): $(ASM_OBJ) $(OBJS) linker.ld
	$(MKDIR) $(BUILD_DIR)
	$(LD) $(LDFLAGS) -o $@ $(ASM_OBJ) $(OBJS)

$(ASM_OBJ): $(BOOT_DIR)/boot.asm
	$(MKDIR) $(BUILD_DIR)
	$(NASM) -felf32 $< -o $@

# C compil
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(MKDIR) $(BUILD_DIR)
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

clean:
	$(RM) $(BUILD_DIR)/*.o $(NAME)

fclean: clean
	$(RM) $(ISO_NAME)
	$(RM) -r $(ISO_DIR)/boot/kernel.bin

re: fclean all

.PHONY: all clean fclean re
