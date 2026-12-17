extern s32 sceKernelGetThreadId(void),sceKernelGetSystemTimeLow(void);
extern void sceKernelSetCompiledSdkVersion606(s32),sceKernelSetCompilerVersion(s32);
extern s32 sceKernelCreateThread(char*,void*,s32,s32,s32,s32);
extern void sceKernelStartThread(s32,s32,s32),psp_main_thread_entry(void);
extern char D_089494A8[],D_08958AF0[] __attribute__((weak));
extern s32 main_thread_stack_kb __attribute__((weak)),main_thread_priority __attribute__((weak)),main_thread_attributes __attribute__((weak));
extern u32 D_00000000 __attribute__((weak));
s32 _start(s32 a,s32 b){
char *name;s32 priority,stack,attr,id;u32 t;
sceKernelSetCompiledSdkVersion606(0x06060010);sceKernelSetCompilerVersion(0x30306);
if(&D_00000000){t=sceKernelGetSystemTimeLow();D_00000000=t^(t<<11);D_00000000=D_00000000^sceKernelGetThreadId()^(u32)&D_00000000;}
name=__builtin_expect(D_08958AF0!=0,1)?D_08958AF0:D_089494A8;
priority=32;if(&main_thread_priority)priority=main_thread_priority;
stack=0x40000;if(&main_thread_stack_kb)stack=main_thread_stack_kb<<10;
attr=__builtin_expect(&main_thread_attributes!=0,1)?main_thread_attributes|0x80000000:0x80000000;
id=sceKernelCreateThread(name,psp_main_thread_entry,priority,stack,attr,0);
if(id>=0){sceKernelStartThread(id,a,b);return 0;}return 1;
}