extern s32 D_08ADB20C; extern char D_0894B968[]; extern void libc_puts(char *);
void psprna_set_silence_fill_mode(void *p,s32 v) { *(s8 *)((char *)p+0x2c)=v; if(v==1) { *(s32 *)((char *)p+0x14)=0; return; } }
void psprna_set_mode_byte_if_global_two(void *p,s32 v) { if(D_08ADB20C==2 && *(s8 *)((char *)p+0x2f)!=v) { *(s8 *)((char *)p+0x2f)=v; return; } }
s32 psprna_get_spu2_core_no(void) { libc_puts(&D_0894B968[0]); return 0; }