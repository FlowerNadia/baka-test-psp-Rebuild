extern char D_0894F700[],D_0894F72C[];extern void rcv_report_error(char*);
typedef struct {s32 p[5];s32 pos;s32 q[5];s32 in,out;s32 z[2];s32 step;} Rcv;
s32 rcv_get_input_count(Rcv*p){if(!p){rcv_report_error(D_0894F700);return -1;}return p->in;}
s32 rcv_get_output_count(Rcv*p){if(!p){rcv_report_error(D_0894F72C);return -1;}return p->out;}
void rcv_decimate_pcm16(Rcv*p,u16*src,s32*n,u16*dst,s32*count){s32 step=p->step; s32 i=p->pos; s32 m=*count*step; s32 lim=m<*n?m:*n; s32 k=0;while(i<lim){u16 v=src[i];i+=step;*dst=v;k++;dst++;}p->out+=k;p->pos=i-lim;p->in+=lim;*n=lim;*count=k;}
s32 mfci_parse_hex_digits(char*p,char**end,s32 base){s32 n=0;for(;;){s32 d;char c=*p;if((u8)(c-'0')<10)d=c-'0';else if((u8)(c-'a')<6)d=c-'a'+10;else if((u8)(c-'A')<6)d=c-'A'+10;else break;n=n*base+d;p++;}*end=p;return n;}