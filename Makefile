.RECIPEPREFIX = >
CXX = g++
AS = nasm
LD = ld
CXXFLAGS = -ffreestanding -O2 -Wall -Wextra -fno-exceptions -fno-rtti -m32 -std=c++17 -I src/kernel -I src/libc
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T linker.ld
KERNEL_OBJS = build/boot.o build/gdt_flush.o build/kernel.o build/vga.o build/string.o build/gdt.o build/idt.o build/keyboard.o build/pe.o build/gui_fb.o
all: kontrastos.iso
build/boot.o: src/boot/boot.asm
> @mkdir -p build
> $(AS) $(ASFLAGS) $< -o $@
build/gdt_flush.o: src/boot/gdt_flush.asm
> @mkdir -p build
> $(AS) $(ASFLAGS) $< -o $@
build/%.o: src/kernel/%.cpp
> @mkdir -p build
> $(CXX) $(CXXFLAGS) -c $< -o $@
build/%.o: src/libc/%.cpp
> @mkdir -p build
> $(CXX) $(CXXFLAGS) -c $< -o $@
kontrastos.kernel: $(KERNEL_OBJS)
> $(LD) $(LDFLAGS) -o $@ $(KERNEL_OBJS)
kontrastos.iso: kontrastos.kernel
> mkdir -p iso/boot/grub
> cp kontrastos.kernel iso/boot/kontrastos.kernel
> cp grub.cfg iso/boot/grub/grub.cfg
> grub-mkrescue -o kontrastos.iso iso
clean:
> rm -rf build kontrastos.kernel kontrastos.iso iso/boot/kontrastos.kernel
