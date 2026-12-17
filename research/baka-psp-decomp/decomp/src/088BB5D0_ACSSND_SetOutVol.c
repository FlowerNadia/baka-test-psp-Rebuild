#define F(p,t,o) (*(t*)((char*)(p)+(o)))
void acssnd_lock(void);void acssnd_unlock(void);void acs_report_error(char*,...);void acssnd_set_fading_flag(void*,s32);
void acssnd_forward_fade_event(void*);void acsfdr_start_fade(void*,s32,s32,s32,s32);
void acsfdr_set_start_callback(void*,void(*)(void*),void*,s32);void acsfdr_set_end_callback(void*,void(*)(void*),void*,s32);
extern char D_0894D068[];
void ACSSND_SetOutVol(void*a,s32 volume){
char*r;void*h;
if(!F(a,s32,0x58)){acs_report_error(D_0894D068);return;}
acssnd_lock();r=(char*)a+F(a,s32,0x10)*12;F(a,s32,0xC4)=volume;
if(F(r,s8,0x1C)!=1){h=F(r,void*,0x20);acssnd_set_fading_flag(a,1);acsfdr_start_fade(h,volume,F(a,s32,0xB8),0,F(a,s32,0xC0));acsfdr_set_start_callback(h,acssnd_forward_fade_event,a,2);acsfdr_set_end_callback(h,acssnd_forward_fade_event,a,5);F(r,s8,0x1C)=3;F(r,s8,0x1D)=0;}
acssnd_unlock();
}