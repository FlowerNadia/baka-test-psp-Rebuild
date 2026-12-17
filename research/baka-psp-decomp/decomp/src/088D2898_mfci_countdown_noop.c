void mfci_countdown_noop(void) {
    register s32 n = 0x27;
loop:
    n = n - 0x14;
    if (n >= 0) goto loop;
}
