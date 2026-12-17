typedef struct {u8 pad[0x1A];u16 count;} HeaderA;
typedef struct {u8 pad[0x34];u16 id;u8 rest[14];} SlotA;
typedef struct {SlotA slots[12];HeaderA*header;} TableA;
extern volatile TableA audio_manager;
extern s32 audio_channel_is_idle(s32);
s32 sound_primary_effect_is_idle(s32 arg0){
s32 a=arg0&65535; s32 total=0,count=0,i;volatile SlotA*p;s32 result;
if(a>=audio_manager.header->count){
i=4;do {total+=audio_channel_is_idle(i&255);i++;count++;}while(i<8);
}else{i=4;p=audio_manager.slots+4;do{if(p->id==a){total+=audio_channel_is_idle(i&255);count++;}i++;p++;}while(i<8);}
return total>=count;
}