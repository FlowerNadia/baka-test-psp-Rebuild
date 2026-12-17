extern s32 libc_default_reent;
typedef struct {s32 zero; s32 value;} TLS922;
s32 libc_get_reent(void) {
 struct {s32 *p;} tls = {0};
 if(tls.p){s32 v=((TLS922*)0)->value;if(v)return v;}
 return libc_default_reent;
}