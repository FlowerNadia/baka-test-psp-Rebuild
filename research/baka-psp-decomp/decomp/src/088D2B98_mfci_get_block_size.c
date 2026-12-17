extern void(*mfci_error_callback)(s32,char*,s32);extern s32 mfci_error_context;extern char D_0894F8F4[],D_0894F90C[],D_0894F924[];
static inline void report(char*m){if(mfci_error_callback)mfci_error_callback(mfci_error_context,m,0);}
typedef struct{s8 a,b,c,d;s32 unit,size,count,pos,bytes,units;} H;
s32 mfci_get_read_bytes(H*p){if(!p){report(D_0894F8F4);return 0;}return p->bytes;}
s32 mfci_get_block_size(H*p){if(!p){report(D_0894F90C);return 0;}return p->unit;}
s32 mfci_get_read_state(H*p){if(!p){report(D_0894F8F4);return 0;}return p->b;}
void mfci_set_block_size(H*p,s32 n){s32 old,pos;if(!p){report(D_0894F924);return;}old=p->unit;pos=p->pos;p->unit=n;p->count=(p->size+n-1)/n;p->pos=(pos*old)/n;p->bytes=p->units*n;}