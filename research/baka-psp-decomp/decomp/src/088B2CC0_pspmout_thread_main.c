typedef struct {
    s8 used;
    s8 flag;
    u8 pad[0x10FE];
} AudioState;

extern AudioState pspmout_instance[1];
extern volatile s32 D_08B1BF24, D_08B1BF28, D_08B1BF2C;
extern void pspmout_update(void *);
extern s32 sceKernelDelayThread(u32);
extern s32 sceKernelExitThread(s32);

static inline void exec_all(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if (pspmout_instance[i].used == 1) {
            pspmout_update(&pspmout_instance[i]);
        }
    }
}

s32 pspmout_thread_main(void) {
    D_08B1BF24 = 0;
    D_08B1BF2C = 0;
    while (1) {
        if (pspmout_instance[0].flag == 1) {
            exec_all();
        } else {
            sceKernelDelayThread(1000);
        }
        if (D_08B1BF24 != 0) {
            break;
        }
        D_08B1BF2C++;
    }
    D_08B1BF28 = -1;
    sceKernelExitThread(0);
    return 0;
}
