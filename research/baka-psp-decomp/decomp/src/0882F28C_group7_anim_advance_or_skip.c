typedef struct {u16 index;u8 p[5];u8 flag;u32 unused,mask;} StateF2;
typedef struct {s32 a;f32 speed; s32 b;f32 end;u8 p[24];} EntryF2;
extern StateF2 group7_anim_state;extern EntryF2 group7_anim_configs[];extern s32 group7_anim_handle;
extern s32 (*pad_api[])(s32);
s32 group7_anim_is_paused(void);s32 gim_texture_is_animated(s32);f32 gim_anim_get_time(s32);void gim_anim_advance_and_sample(s32,f32);
s32 group7_anim_advance_or_skip(u8 a){s32 key=pad_api[4](0);
if(a)return 1;
if(key&group7_anim_state.mask)return 1;
if(gim_texture_is_animated(group7_anim_handle)!=0){if(group7_anim_is_paused()==0)gim_anim_advance_and_sample(group7_anim_handle,group7_anim_configs[group7_anim_state.index].speed);}
if(group7_anim_state.flag==0){if(!(gim_anim_get_time(group7_anim_handle)<group7_anim_configs[group7_anim_state.index].end))return 1;}
return 0;}