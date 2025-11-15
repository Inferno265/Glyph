.set ALIGN, 1<<0
.set NORELOC, 1<<1
.set FLAGS, (ALIGN | NORELOC)
.set MAGIC, 0x1BADB002
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

.section .data
stack_bottom:
    .skip 16384 # 16 KiB stack
stack_top:

.section .text
.global _start
.extern kernel_entry
_start:
    mov $stack_top, %esp

    call kernel_entry

1:  cli
    hlt
    jmp 1b