ASM_SOURCES := $(wildcard src/*.s)
ASM_OBJECTS := $(patsubst src/%.s, src/%.o, $(ASM_SOURCES))


C_SOURCES := $(wildcard src/*.c)
C_OBJECTS := $(patsubst src/%.c, src/%c.o, $(C_SOURCES))

%.o: %.s
	mkdir -p $(dir $@)
	i686-elf-as $< -o $@
%c.o: %.c
	mkdir -p $(dir $@)
	i686-elf-gcc -c $< -o $@ -ffreestanding -O2 -Wall -Wextra -std=gnu99 -m32

Glyph.iso: $(ASM_OBJECTS) $(C_OBJECTS) 
	i686-elf-gcc -T linker.ld -o kernel.bin -ffreestanding -O2 -nostdlib $(ASM_OBJECTS) $(C_OBJECTS) -lgcc
	mkdir -p iso/boot/grub/fonts
	cp kernel.bin iso/boot/kernel.bin
	cp grub.cfg iso/boot/grub/grub.cfg
	cp cp437.pf2 iso/boot/grub/fonts/cp437.pf2
	grub-mkrescue -o $@ iso
	rm -rf $(ASM_OBJECTS) $(C_OBJECTS)
	rm -rf iso/
