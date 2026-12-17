typedef struct { u8 pad[8]; u32 *commands; } GuState;
extern GuState *D_08AE9C88;
extern f32 D_08956814, D_08956818;
void gu_clear_context_buffers(GuState *, s32);
void gu_clear(s32 a) { gu_clear_context_buffers(D_08AE9C88,a); }
void gu_set_clear_depth(s32 a) { *(s32 *)((u8 *)D_08AE9C88+0xD4)=a; }
void gu_set_clear_stencil(s32 a) { *(s32 *)((u8 *)D_08AE9C88+0xD0)=a; }
void gu_set_viewport(s32 a,s32 b,s32 c,s32 d) {
 union { f32 f; u32 u; } x,y,z,w;
 u32 *p,*q;
 x.f=(f32)c*D_08956814;
 y.f=(f32)d*D_08956818;
 z.f=(f32)a;
 w.f=(f32)b;
 p=D_08AE9C88->commands;
 q=p+1;
 p[0]=(x.u>>8)|0x42000000;
 D_08AE9C88->commands=q+3;
 q[0]=(y.u>>8)|0x43000000;
 q[1]=(z.u>>8)|0x45000000;
 q[2]=(w.u>>8)|0x46000000;
}

s8 *libc_strstr(s8*a,volatile s8*b){
s32 i=0,c;s8*r;
if(!*a){c=*b;r=0;if(!c)r=a;return r;}
again:c=*b;
next:if(!c)return a;
if(c!=a[i++])goto mismatch;
c=b[i];goto next;
mismatch:a++;i=0;if(*a)goto again;return 0;
}
s32 libc_strncmp(s8*a,s8*b,u32 n){
if(!n)return 0;
while(n-- && *a==*b && n && *a){a++;b++;}
return (u8)*a-(u8)*b;
}
s8 *libc_strncat(s8*a,s8*b,u32 n){s8*r=a;while(*a)a++;while(n--){s8 c=*b++;*a++=c;if(!c)break;if(n==0)*a=0;}return r;}
