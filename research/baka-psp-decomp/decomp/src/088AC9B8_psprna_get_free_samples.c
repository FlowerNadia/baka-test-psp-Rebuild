/* identical to psprna_set_pause (matched), with its names changed by decompdecomp */
extern void pspm_get_free_samples(s32);
extern void libc_puts(char *);
extern char D_0894B968[];
extern s32 D_08ADB20C;
void psprna_get_free_samples(void *p) { pspm_get_free_samples(*(s32 *)((char *)p+0x10)); }
void psprna_set_silence_fill_mode(void *p, s8 v) { *(s8 *)((char *)p+0x2c)=v; if(v==1) *(s32 *)((char *)p+0x14)=0; }
void psprna_set_mode_byte_if_global_two(void *p,s8 v) { if(D_08ADB20C==2) { if(*(s8 *)((char *)p+0x2f)!=v) *(s8 *)((char *)p+0x2f)=v; } }
s32 psprna_get_spu2_core_no(void) { libc_puts(D_0894B968); return 0; }