# kfs_1

A minimal 32-bit x86 kernel written from scratch in C and assembly, made for the first project of the 42 *Kernel From Scratch* series.

It boots with GRUB through the Multiboot standard, sets up its own stack, and writes to the screen in VGA text mode. It does not rely on any standard library: the few helpers it needs, such as `ft_printf`, are part of the project.
