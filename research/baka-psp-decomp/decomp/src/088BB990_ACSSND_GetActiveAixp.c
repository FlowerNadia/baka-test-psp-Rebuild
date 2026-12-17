#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
extern void acs_report_error(char*,...);extern char D_0894D1A0[];
s32 ACSSND_GetActiveAixp(void*p){s32 r;if(!F(p,s32,0x58)){acs_report_error(D_0894D1A0);r=0;}else{r=0;if(__builtin_expect(F(p,s32,0x9c)!=0,1)){void*o=F(p,void*,8);r=((s32(*)(void*))(*(void***)o)[17])(o);}}return r;}