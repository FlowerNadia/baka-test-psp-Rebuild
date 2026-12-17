extern s8 D_0894BD90[], pspci_device_prefix[];
extern volatile s32 D_0895E364;
extern u8 D_0895E374[], pspci_directory[];

void *pspci_init_paths(void) {
    { typedef struct {s8 bytes[7];} Copy7; *(Copy7*)pspci_device_prefix=*(Copy7*)D_0894BD90; }
    (void)D_0895E364;
    pspci_directory[0] = 0;
    return D_0895E374;
}
