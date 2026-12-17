typedef struct {
    u8 p[8];
    s64 size;
    u8 q[20];
    s32 count;
    s32 state;
} FileAE;

s64 pspCiGetFileSize(char *name);

u32 pspci_query_file_info(FileAE *p, s32 mode) {
    u32 value = 0;
    s64 temp;
    u32 result = 0;
    s32 high;
    if (p) {
        switch (mode) {
            case 200:
                temp = (s64)p->count * 2048;
                if (p->size < temp) {
                    temp = p->size;
                }
                high = (s32)(temp >> 32);
                goto highword;
            case 201:
                temp = (s64)p->count * 2048;
                if (p->size < temp) {
                    temp = p->size;
                }
                value = temp;
                break;
            case 202:
                high = (s32)(pspCiGetFileSize((char *)p) >> 32);
                goto highword;
            case 204:
                high = (s32)(pspCiGetFileSize((char *)p) >> 32);
            highword:
                value = (s64)high;
                break;
            case 203:
                value = pspCiGetFileSize((char *)p);
                break;
            case 205:
                value = pspCiGetFileSize((char *)p);
                break;
            case 299:
            one:
                value = 1;
                break;
            case 300:
                value = (u32)p->size;
                break;
            case 400:
                if (p->state != 3) {
                    goto one;
                }
                break;
        }
        result = value;
    }
    return result;
}
