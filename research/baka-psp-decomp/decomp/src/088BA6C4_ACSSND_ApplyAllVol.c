extern void acs_report_error(char*);extern char D_0894CDC4[];
extern void acssnd_lock(void),acssnd_unlock(void),acssnd_update_faders(void*),acssnd_process_fade_completion(void*),acssnd_apply_voice_volume(void*,void*);
#define I(a,o) (*(s32*)((u8*)(a)+(o)))
void ACSSND_ApplyAllVol(void*a){s32 i;u8*p; s8*q;if(!I(a,0x58)){acs_report_error(D_0894CDC4);return;}acssnd_lock();if(*(s8*)((u8*)a+0xAC)==1)acssnd_update_faders(a);for(i=0;i<I(a,0xA8);i++){if(I(a,0xD0)==1||*(s8*)((u8*)a+0x1C+i*12))acssnd_apply_voice_volume(a,(u8*)a+0x18+i*12);}acssnd_process_fade_completion(a);acssnd_unlock();}