// KittyyOS Copyright(C) OPSEC LEVEL = UNTER DAS OS

#include "hhdm.h"
#include <partition.h>
#include <stdint.h>
#include <vga.h>
#include <panic.h>
#include <colors.h>
#include <isr.h>
#include <idt.h>
#include <flush.h>
#include <keyboard.h>
#include <gdt.h>
#include <bios.h>
#include <paging.h>
#include <ata.h>
#include <storage.h>
#include <kernel.h>
#include <pmm.h>
#include <mem.h>
#include <tsc.h>
#include <types.h>
#include <sound.h>
#include <vfs.h>
#include <ramfs.h>
#include <tools.h>
#include <fb.h>
#include <fbcolors.h>
#include <heap.h>
#include <pit.h>
#include <kprint.h>
#include <cpu.h>
#include <pci.h>
#include <devfs.h>
#include <fat32.h>
#include <fat12.h>
#include <scheduler.h>
#include <bootinfo.h>

vfs_node_t* vfs_cwd;

uint16_t mem_count;

uint64_t mem_size;
uint64_t mb;

void init() {
    // HEAP
    heap_init();

    // GDT
    gdt_init();

    // IDT
    idt_init();
    isr_install();

    // TSC
    calibrate_tsc();

    // PIT
    pit_init(100);

    // Boot device check
    storage_init();

    // VFS Root
    vfs_init();

    // Devfs
    vfs_register(&devfs);
    vfs_node_t *dev_dir = vfs_mkdir(vfs_root, "dev");
    if (!dev_dir) {
        log_error("Failed to create /dev!\n");
        return;
    }

    if (!vfs_mount("/dev", "devfs")) {
        log_error("Failed to mount DevFS");
        return;
    }

    devfs_init();
    log_kernel("DevFS mounted!\n");

    // tmp fs
    vfs_register(&ramfs_fs);
    vfs_mkdir(vfs_root, "tmp");
    vfs_mount("/tmp", "ramfs");
    log_kernel("TmpFS mounted!\n");

    // Root
    vfs_register(&fat32_fs);

    char device_path_root[64];

    snprintf(device_path_root, sizeof(device_path_root), "/dev/%s", g_root_partition->block.name);

    if (fat32_mount(device_path_root, "/")) {
        log_kernel("FAT32 mount successful!\n");
    } else {
        log_kernel("FAT32 mount failed!\n");
    }    

    if (vfs_root) {
        log_kernel("FAT32 mounted!\n");
    } else {
        log_error("FAT32 not mounted!\n");
    }

    // Boot
    vfs_mkdir(vfs_root, "boot");
    vfs_register(&fat12_fs);
    
    char device_path_boot[64];

    snprintf(device_path_boot, sizeof(device_path_boot), "/dev/%s", g_boot_partition->block.name);

    if (fat12_mount(device_path_boot, "/boot")) {
        log_kernel("FAT12 mount successful!\n");
    } else {
        log_kernel("FAT12 mount failed!\n");
    }

    enable_interrupts();
    log_kernel("Enabled interrupts!\n");

    vfs_cwd = vfs_root;
}

void kernel (void) {
    mem_size = get_ram_size();
    mb = mem_size / (1024 * 1024);

    // PMM
    pmm_init(get_ram_size());

    paging_init();
    boot_info_relocate();
    check_video_mode();

    init();

    scheduler_start();

    while (1) {
        // keyboard_poll();
    }
}
