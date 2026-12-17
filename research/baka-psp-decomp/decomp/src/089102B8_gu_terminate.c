s32 sceGeUnsetCallback(s32);
s32 sceKernelDeleteEventFlag(s32);
extern s32 D_08AE9C10[], D_08AE9C40[];
s32 gu_terminate(void) {
s32 r=0x80000001;
if (__builtin_expect(D_08AE9C40[0]!=0,1)) {
sceKernelDeleteEventFlag(D_08AE9C10[11]);
sceGeUnsetCallback(D_08AE9C40[8]);
D_08AE9C10[11]=-1; r=0;
D_08AE9C40[8]=-1; D_08AE9C40[18]=0; D_08AE9C40[0]=0;
} return r;
}