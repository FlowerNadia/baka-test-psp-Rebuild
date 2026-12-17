#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern void gim_texture_set_clut_params(void*,s32,u32,s32);
s32 gim_anim_is_looping(void*p){s32 r=0;if(p)r=__builtin_allegrex_ext(F(p,u32,4)^128,7,1);return r;}
s32 gim_anim_get_track(void*p,s32 i){s32 r=0;if(!p)goto end;if(i<0)goto end;if(i<F(p,s32,0x58))r=F(p,s32*,0x54)[i];end:return r;}
s32 gim_texture_count_mask_transitions(void*p){s32 r=0;u32 x;void*q;if(p){q=F(p,void*,12);if(q){x=F(q,u32,36);if(x){x=x^(x>>1);x=(x&0x55555555)+((x>>1)&0x55555555);x=(x&0x33333333)+((x>>2)&0x33333333);x=(x+(x>>4))&0x0f0f0f0f;x=x+(x>>8);x=x+(x>>16);r=x&255;}}}return r;}
void gim_texture_select_clut_field(void*p,s32 n){void*q;u32 x,m; s32 shift;if(p){q=F(p,void*,12);F(p,s32,96)=n;if(q){x=F(q,u32,36);if(x){s32 i=n-1;x^=x>>1;m=1;while(i>=0){i--;m+=(x-m)^x;}m=(x-m)^x;n=__builtin_allegrex_bitrev(m);n=__builtin_allegrex_clz(n);m>>=n;gim_texture_set_clut_params(p,n,m,0);}else{gim_texture_set_clut_params(p,0,255,0);}}}}