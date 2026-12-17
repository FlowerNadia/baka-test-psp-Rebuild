extern void audio_stop_channel_immediate(u8);extern void audio_stop_channel(u8);
typedef struct{u8 pad[0x34];u16 key;u8 tail[14];} R2;
typedef struct{u8 pad[22];u16 count0;u16 gap;u16 count1;} Info2;
extern volatile struct{R2 rec[12];Info2*info;} audio_manager;
void sound_stop_primary_effect_id(s32 n){volatile R2* volatile savedp;volatile s32 savedi,savedid;s32 id=(u16)n,i;volatile R2*p;if(id>=audio_manager.info->count1){i=4;do{savedi=i;audio_stop_channel_immediate((u8)i);i=savedi+1;}while(i<8);return;}i=4;p=&audio_manager.rec[4];do{if(p->key==id){savedid=id;savedi=i;savedp=p;audio_stop_channel((u8)i);p=savedp;i=savedi;id=savedid;}i++;p++;}while(i<8);}
