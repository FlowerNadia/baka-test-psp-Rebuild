/* identical to psp_read_mapped_fd (matched), with its names changed by decompdecomp */
extern s32 sceKernelStdin(void),sceKernelStdout(void),sceKernelStderr(void);extern s32 sceIoWrite(s32,void*,s32);
typedef union {u64 d;struct{s32 lo,hi;}s;} Pair;
s32 psp_write_mapped_fd(s32 a,void*buf,s32 n) {
s32 v,r;Pair u1,u2,u3;
u1.s.lo=a;u1.s.hi=1;
if(a==u1.s.hi)goto case1;
u3.s.lo=a;u2=u1;u2.s.hi=(a<2);
if(u2.s.hi)goto lt2;
u3.s.hi=2;
if(u3.s.lo==u3.s.hi)goto case2;
def:v=u3.s.lo;
join:r=-9;if(v>=0)r=sceIoWrite(v,buf,n);return r;
case2:v=sceKernelStderr();goto join;
lt2:if(u3.s.lo!=0)goto def;v=sceKernelStdin();goto join;
case1:v=sceKernelStdout();goto join;
}