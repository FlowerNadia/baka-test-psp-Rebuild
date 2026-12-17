u32 cpk_mount_align_up_32(u32 a) {
    if (a & 0x1F)
        a = (a & ~0x1FU) + 0x20;
    return a;
}