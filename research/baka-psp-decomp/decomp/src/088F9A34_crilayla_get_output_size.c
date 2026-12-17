extern char D_089544F0[],D_089545E0[];
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
char*cri_error_code_string(s32 a){s32 n,off,i;char*strings;char*base=D_089545E0;i=0;if(F(base,s32,4)){off=0;strings=base+4;again:i++;n=i*8;if(F(base,s32,off)!=a){if(F(strings,s32,n)==0)goto fail;off=n;goto again;}return F(strings,char*,off);}fail:return D_089544F0;}
s32 handle_manager_is_slot_address(void*p,u32 a){s32 r=0;u32 base,size;if(a){base=F(p,u32,16);size=F(p,u32,0);if(a>=base&&a<(u32)(base+size*F(p,s32,4)))r=((a-base)%size)==0;}return r;}
extern void cri_report_error_code(s32,char*,s32);extern char D_08954714[];
void*handle_manager_get_used_slot(void*p,s32 i){void*r=0;if(i<F(p,s32,4)){if(F(F(p,char*,20),s8,i))r=F(p,char*,16)+i*F(p,s32,0);}else{cri_report_error_code(0,D_08954714,-2);r=0;}return r;}
extern void crilayla_read_body_size(void*,s32,s32*);
void crilayla_get_output_size(void*a,s32 b,s32*out){s32 x[4];crilayla_read_body_size(a,b,x);if(x[0]>=0)*out=x[0]+256;else *out=-1;}