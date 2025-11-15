#include "vga.h"
#include "gdt.h"

void kernel_entry() {
    init_gdt();
    cls();
    for (int i = 0; i < 128; i++) {
        printf("%s", i);
    }
}