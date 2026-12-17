extern void audio_stop_channel_immediate(u8);extern void audio_stop_channel(u8);
typedef struct{u8 pad[0x34];u16 key;u8 tail[14];} R2;
typedef struct{u8 pad[42];volatile u16 count;} Info2;
extern struct{R2 rec[12];Info2*info;} audio_manager;
void sound_stop_secondary_effect_id(s32 n){R2* volatile savedp;volatile s32 savedi,savedid;s32 id=n&65535,i;R2*p;if(id>=audio_manager.info->count){i=8;do{savedi=i;audio_stop_channel_immediate((u8)i);i=savedi+1;}while(i<12);return;}i=8;p=&audio_manager.rec[8];do{if(p->key==id){savedid=id;savedi=i;savedp=p;audio_stop_channel((u8)i);p=savedp;i=savedi;id=savedid;}i++;p++;}while(i<12);}