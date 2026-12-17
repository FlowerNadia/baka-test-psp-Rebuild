s32 fpl_pool_allocation_size(void *, s32);
s32 sceKernelLockLwMutex(void *, s32, void *);
s32 sceKernelUnlockLwMutex(void *, s32);
s32 fpl_heap_query_allocation(void *a, s32 b, s32 *c, s32 *d, void **e) {
s32 r, v, n; u32 result; void *p,*head,*mutex;
if (!a || *(void**)a != (char*)a+1) goto bad;
mutex=(char*)a+0x38;
r=sceKernelLockLwMutex(mutex,1,0); if(r<0)return r; result=r;
if(r>=0) {
p=*(void**)((char*)a+0x5c); head=(char*)a+0x58;n=0;
loop:
if (__builtin_expect(b!=0,1) && (v=fpl_pool_allocation_size((char*)p+8,b))>=0)goto found;
++n;
if(p!=head){p=*(void**)((char*)p+4);goto loop;}
if(d)*d=n;
if(!b){sceKernelUnlockLwMutex(mutex,1);return 0;}
else {sceKernelUnlockLwMutex(mutex,1);goto bad;}
goto done;
found:
sceKernelUnlockLwMutex(mutex,1);
if(c)*c=v;if(e)*e=p;if(d){b=0;if(p!=head)b=n+1;*d=b;}return 1;
} goto done;
bad: return 0x80000100;
done: return result;
}