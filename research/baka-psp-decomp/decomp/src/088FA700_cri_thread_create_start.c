typedef struct Thr2{s32 id,fn,arg;char*name;s32 priority;}Thr2;
extern void cri_thread_set_module_pointer(void);extern void memset(void*,s32,u32);extern void cri_report_error(s32,char*);extern void cri_report_error_code(s32,char*,s32);
extern char D_08954930[],D_0895493C[],D_08954960[],D_08954984[],D_08954990[];
extern s32 cri_thread_entry(s32,void*);extern s32 sceKernelGetThreadCurrentPriority(void);extern s32 sceKernelCreateThread(char*,s32(*)(s32,void*),s32,s32,s32,void*);extern s32 sceKernelStartThread(s32,s32,void*);
static inline __attribute__((always_inline)) Thr2 *make_thread(void*mem,s32 stack,u32 size,s32 fn,s32 arg,char*name){
    u32 p;
    char *new_var;
    s32 invalid;
    cri_thread_set_module_pointer();
    invalid = (mem == 0) | (fn == 0);
    if (invalid != 0) {
        cri_report_error_code(0, D_08954930, -2);
        return 0;
    }
    new_var = D_08954990;
    if (size < 40) {
        cri_report_error_code(0, new_var, -3);
        return 0;
    }
    if (stack <= invalid) stack = 8192;
    memset(mem, 0, size);
    {
        u32 aligned = (u32)mem + 7;
        aligned = __builtin_allegrex_ins(aligned, 0, 0, 3);
        p = aligned;
    }
    if (!name) name = D_08954984;
    ((u32*)p)[1] = fn;
    ((u32*)p)[2] = arg;
    ((u32*)p)[3] = (u32)name;
    {s32 *q = (s32*)p; q[4] = sceKernelGetThreadCurrentPriority();}
    {s32 *q = (s32*)p; q[0] = sceKernelCreateThread(name, cri_thread_entry, q[4], stack, 0, 0);}
    if (((s32*)p)[0] <= 0) {
        cri_report_error(0, D_0895493C);
        return 0;
    }
    if (sceKernelStartThread(((s32*)p)[0], 4, &p) != 0) {
        cri_report_error(0, D_08954960);
        return 0;
    }
    return (Thr2*)p;
}

Thr2 *cri_thread_create_start(void*m,u32 n,s32 st,s32 fn,s32 arg,char*name){return make_thread(m,st,n,fn,arg,name);}