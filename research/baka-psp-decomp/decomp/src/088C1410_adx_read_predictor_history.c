typedef struct {u16 magic;s16 length;u8 pad[14];u8 version,revision;u8 pad2[4];u16 a,b,c,d;} Header1410;
static inline u16 swap1410(u16 v){return(v>>8)|(v<<8);}
static inline s16 swaps1410(s16 v){return __builtin_allegrex_ext(v,8,8)|(v<<8);}
s32 adx_read_predictor_history(Header1410*p,s32 n,s16*a,s16*b){u8 version[2];s16 length;s32 ret;u8 v;
if(n<20)goto error;if(swap1410(p->magic)!=0x8000)goto error;
length=swaps1410(p->length);if(length<16)goto error;
v=p->version;{u8*dst=version;dst[1]=p->revision;dst[0]=v;}
if(v<4){b[1]=0;a[1]=0;b[0]=0;a[0]=0;goto success;}
if(n<32)goto error;ret=-1;if(length<28)goto out;
a[0]=swap1410(p->a);b[0]=swap1410(p->b);a[1]=swap1410(p->c);b[1]=swap1410(p->d);
success:ret=0;goto out;error:ret=-1;out:return ret;}