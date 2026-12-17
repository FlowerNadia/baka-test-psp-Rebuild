typedef struct DisplayCtx {s32 words[13];} DisplayCtx;
typedef struct DisplayCallbacks {void(*before)(void);void(*after)(void);void(*other)(void);void(*changed)(s32,s32,s32);} DisplayCallbacks;
extern DisplayCtx D_08AE9C40;extern DisplayCallbacks D_08AEA178;
extern s32 sceDisplaySetFrameBuf(void*,s32,s32,s32);
s32 gu_swap_display_buffers(void)
{
    s32 old, tmp;
    if (D_08AEA178.before) D_08AEA178.before();
    old = D_08AE9C40.words[11];
    tmp = D_08AE9C40.words[12];
    D_08AE9C40.words[12] = old;
    D_08AE9C40.words[11] = tmp;
    if (D_08AE9C40.words[2] == 1)
        sceDisplaySetFrameBuf((void*)(D_08AE9C40.words[5] + old), D_08AE9C40.words[10], D_08AE9C40.words[9], 0);
    if (D_08AEA178.after) D_08AEA178.after();
    if (D_08AEA178.changed) D_08AEA178.changed(D_08AE9C40.words[9], D_08AE9C40.words[11], D_08AE9C40.words[10]);
    return D_08AE9C40.words[11];
}
