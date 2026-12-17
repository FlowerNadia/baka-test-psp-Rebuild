extern void libc_abort(void);
extern char D_08954F98[],D_08954FAC[],D_08954FE4[],D_08955018[],D_0895505C[],D_0895507C[],D_089550A0[],D_089550B8[],D_089550D4[],D_0895510C[];
char * __attribute__((noinline)) runtime_abort_message(s32 a){char*r=0;switch(a){case 1:r=D_08954F98;break;case 2:r=D_08954FAC;break;case 3:r=D_08954FE4;break;case 4:r=D_08955018;break;case 5:r=D_0895505C;break;case 6:r=D_0895507C;break;case 7:r=D_089550A0;break;case 8:r=D_089550B8;break;case 9:r=D_089550D4;break;}return r;}
extern s32 *libc_default_reent;extern void libc_fprintf(s32,char*,...);
void __attribute__((noinline)) runtime_print_abort_reason(s32 a){s32 f=libc_default_reent[3];char *fmt=D_0895510C;char *p=runtime_abort_message(1);libc_fprintf(f,fmt,p,runtime_abort_message(a));}
void runtime_abort_da7c(void){libc_abort();do{}while(1);return;}
void runtime_abort_with_reason(s32 a){runtime_print_abort_reason(a);libc_abort();for(;;){}}