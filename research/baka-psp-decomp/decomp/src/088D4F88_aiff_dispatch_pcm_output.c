extern void aiff_output_pcm16_be(void*),aiff_output_pcm8(void*),rcv_convert_sj_loop(void*),rcv_report_error(char*);
extern char D_0894FD6C[],D_0894FD74[],D_0894F6D8[];
extern s32 libc_memcmp(void*,void*,s32);
extern void libc_copy_bytes(void*,void*,s32);
void aiff_dispatch_pcm_output(void*p){if(*(s16*)((u8*)p+0x9c)==1)aiff_output_pcm8(p);else aiff_output_pcm16_be(p);}
s32 au_probe_header(void*p){s32 r=1;if(libc_memcmp(p,D_0894FD6C,4)!=0){r=0;if(libc_memcmp(p,D_0894FD74,4)==0)r=1;}return r;}
void rcv_copy_pcm16(void*p,void*src,s32*a,void*dst,s32*b){s32 n=*a;if(n<*b)*b=n;else {n=*b;*a=n;}libc_copy_bytes(dst,src,n*2);*(s32*)((u8*)p+0x2c)+=n;*(s32*)((u8*)p+0x30)+=n;}
void rcv_service_one(void*p){if(!p)rcv_report_error(D_0894F6D8);else if(((s32*)p)[1]==1)rcv_convert_sj_loop(p);}
