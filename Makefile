SRC_DIR    = src
BOOT_DIR   = boot
BUILD_DIR  = build
ISO_DIR    = iso
GRUB_DIR   = $(ISO_DIR)/boot/grub

SRCS       = $(SRC_DIR)/kernel_main.c \
             $(SRC_DIR)/lib/ft_string.c \
			 $(SRC_DIR)/lib/ft_stdio.c
OBJS       = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

ASM_OBJ    = $(BUILD_DIR)/boot.o
NAME       = $(BUILD_DIR)/kernel.bin
ISO_NAME   = myos.iso

CC         = gcc
LD         = ld
NASM       = nasm
RM         = rm -f
MKDIR      = mkdir -p

CFLAGS     = -Wall -Wextra -Werror \
             -m32 -ffreestanding \
             -fno-builtin -fno-stack-protector \
             -fno-exceptions -nostdlib -nodefaultlibs
LDFLAGS    = -m elf_i386 -T linker.ld

CFLAGS    += -I$(SRC_DIR)/include

all: $(ISO_NAME)

# boot ISO
$(ISO_NAME): $(NAME)
	$(MKDIR) $(GRUB_DIR)
	cp $(NAME) $(ISO_DIR)/boot/kernel.bin
	cp grub.cfg $(GRUB_DIR)
	grub-mkrescue -o $(ISO_NAME) $(ISO_DIR)

$(NAME): $(ASM_OBJ) $(OBJS) linker.ld
	$(MKDIR) $(BUILD_DIR)
	$(LD) $(LDFLAGS) -o $@ $(ASM_OBJ) $(OBJS)

$(ASM_OBJ): $(BOOT_DIR)/boot.asm
	$(MKDIR) $(BUILD_DIR)
	$(NASM) -felf32 $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(MKDIR) $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(BUILD_DIR)/*.o $(BUILD_DIR)/lib/*.o $(NAME)

fclean: clean
	$(RM) $(ISO_NAME)
	$(RM) -r $(ISO_DIR)/boot/kernel.bin

re: fclean all

.PHONY: all clean fclean re
