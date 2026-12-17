typedef struct GuInit {s32 active;u8 pad[16];void *edram;s32 list; s32 x; s32 cb;}GuInit;
extern GuInit D_08AE9C40;
typedef struct GuSignal {u8 pad[44];s32 event;}GuSignal;
extern GuSignal D_08AE9C10;
extern char D_08949B60[];extern u32 D_08956470[];
void gu_ge_signal_callback(void);void gu_ge_finish_callback(void);void gu_reset_contexts(void);
void *sceGeEdramGetAddr(void);
s32 sceKernelCreateEventFlag(const char*,s32,s32,void*);
s32 sceKernelDeleteEventFlag(s32);
typedef struct GuCB {void(*signal)(void);void*sigarg;void(*finish)(void);void*finarg;}GuCB;
s32 sceGeSetCallback(GuCB*);
s32 sceGeUnsetCallback(s32);
s32 sceGeListEnQueue(void*,void*,s32,void*);
s32 sceGeListSync(s32,s32);s32 sceGeDrawSync(s32);

s32 gu_initialize(void) {
    GuCB cb;
    s32 ret;

    if (D_08AE9C40.active) {
        return 0x80000020;
    }
    D_08AE9C40.edram = sceGeEdramGetAddr();
    gu_reset_contexts();
    ret = sceKernelCreateEventFlag(D_08949B60, 0x200, 1, NULL);
    if (ret < 0) {
        return ret;
    }
    D_08AE9C10.event = ret;
    cb.signal = gu_ge_signal_callback;
    cb.sigarg = &D_08AE9C10;
    cb.finish = gu_ge_finish_callback;
    cb.finarg = &D_08AE9C10;
    ret = sceGeSetCallback(&cb);
    if (ret < 0) {
        sceKernelDeleteEventFlag(D_08AE9C10.event);
        D_08AE9C10.event = -1;
        return ret;
    }
    D_08AE9C40.cb = ret;
    ret = sceGeListEnQueue(D_08956470, NULL, -1, NULL);
    if (ret < 0) {
        sceKernelDeleteEventFlag(D_08AE9C10.event);
        sceGeUnsetCallback(D_08AE9C40.cb);
        D_08AE9C10.event = -1;
        D_08AE9C40.cb = -1;
        return ret;
    }
    D_08AE9C40.list = ret;
    sceGeListSync(ret, 0);
    sceGeDrawSync(0);
    D_08AE9C40.active = 1;
    return 0;
}
