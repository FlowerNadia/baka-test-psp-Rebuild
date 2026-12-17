typedef struct {u8 pad[8];u32 *commands;} GuState;
extern GuState *D_08AE9C88;
static inline void emit(s32 cmd,u32 v){u32*p=D_08AE9C88->commands;*p++=((u32)cmd<<24)|v;D_08AE9C88->commands=p;}
static inline void emitf(s32 cmd,f32 value){union{f32 f;u32 u;}v;v.f=value;emit(cmd,v.u>>8);}
void gu_set_viewport(s32 a,s32 b,s32 c,s32 d){emitf(0x42,(f32)c*0.5f);emitf(0x43,(f32)d*-0.5f);emitf(0x45,(f32)a);emitf(0x46,(f32)b);}
s8 *libc_strstr(s8 *a,s8 *b){
s32 i; s8 c; s8 *r;
if(!*a){r=0;if(!*b)r=a;return r;}
again:i=0;c=*b;
next:if(c){if(c==a[i]){i++;c=b[i];goto next;}a++;if(!*a)return 0;goto again;}return a;
}
s32 libc_strncmp(s8*a,s8*b,u32 n){
if(!n)return 0;
while(n-- && *a==*b && n && *a){a++;b++;}
return *(u8*)a-*(u8*)b;
}
s8 *libc_strncat(s8*a,s8*b,s32 n){s8*r=a;s32 k=n-1;s8 c;while(*a)a++;
loop:if(n--){c=*b++;*a++=c;if(c){if(n==0)*a=0;goto loop;}}return r;}
