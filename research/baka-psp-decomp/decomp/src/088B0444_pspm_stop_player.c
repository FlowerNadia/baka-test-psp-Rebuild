#define F(p,t,o) (*(t*)((char*)(p)+(o)))
void pspm_enter_critical(void);void pspm_leave_critical(void);void pspm_resampler_stop(s32);
typedef void(*Method)(void*);
void pspm_stop_player(void*a){s32*p;s32 i;void**q;void*obj;Method cb;if(a){pspm_enter_critical();if(F(a,s8,1)){i=0;if((s8)F(a,u8,3)>0){p=(s32*)((char*)a+4);do{s32 v=*p;i++;p++;pspm_resampler_stop(v);}while(i<(s8)F(a,u8,3));}i=0;if((s8)F(a,u8,3)>0){q=(void**)((char*)a+20);do{obj=*q;i++;cb=F(F(obj,void*,0),Method,20);q++;cb(obj);}while(i<(s8)F(a,u8,3));}F(a,s8,1)=0;}pspm_leave_critical();}}