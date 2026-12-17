#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern void acs_report_error(char*,...),acssnd_lock(void),acssnd_unlock(void);extern char D_0894D0D4[],D_0894D098[],D_0894D104[];
s32 acssnd_get_track_volume(void*p,s32 i){s32 r=0;if(!F(p,s32,0x9c))goto done;if(i<0)goto done;if(i<F(p,s32,0x8c)){s32*q=F(p,s32*,0xc8);if(q)r=q[i];}done:return r;}
void ACSSND_SetLpFlg(void*p,s32 b){s32 i;char*q;if(!F(p,s32,0x58)){acs_report_error(D_0894D0D4);return;}if(F(p,s32,0xa8)<=0)return;i=0;q=(char*)p+24;do{void*o=*(void**)q;((void(*)(void*,s32))(*(void***)o)[16])(o,b);i++;q+=12;}while(i<F(p,s32,0xa8));}
void ACSSND_SetOutVolNextPlayback(void*p,s32 b){if(__builtin_expect(F(p,s32,0x58)!=0,0)){acssnd_lock();F(p,s32,0xd8)=1;F(p,s32,0xd4)=b;acssnd_unlock();}else acs_report_error(D_0894D098);}
void*ACSSND_GetActiveAdxt(void*p){void*r;if(!F(p,s32,0x58)){acs_report_error(D_0894D104);r=0;}else{r=0;if(F(p,s32,0x9c)!=1){void*o=F(p,void*,8);r=((void*(*)(void*))(*(void***)o)[17])(o);}}return r;}