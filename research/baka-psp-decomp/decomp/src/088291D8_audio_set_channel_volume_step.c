typedef struct {s32 handle; u8 pad[52]; s16 level; u8 p[2]; u8 setting; u8 q[7];} Slot;
extern u8 audio_manager[];
extern s16 audio_lookup_channel_volume(u8,s32);
extern void acs_set_output_volume(s32,s32);
static inline void setlevel(u8 n,s16 v){
 volatile s32 *p;
 if(n<12 && v>=-960 && v<=0){
 p=(s32*)((u32)audio_manager+((n<<6)+(n<<2)));
 acs_set_output_volume(*p,v);
 }}
void audio_set_channel_volume_step(u8 n,s32 v){if(n<12 && v<11){Slot*base=(Slot*)audio_manager;volatile Slot*p=(volatile Slot*)((u32)base+((n<<6)+(n<<2)));p->setting=v;p->level=audio_lookup_channel_volume(n,v);setlevel(n,p->level);}}