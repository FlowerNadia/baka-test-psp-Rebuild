typedef struct{u8 pad[0xc0];s32 base;volatile u8 current;u8 previous;u8 tail[2];} State;
extern State title_scene_state;
extern struct{u8 pad[0x14];void(*seed)(s32);s32(*random)(s32);u8 gap[0x34];s32(*time)(void);}D_0893C00C;
extern struct{u8 pad[0x130];s32 value;}sprite_resource_table;
extern s32 title_pack_get_offset(u16);extern s32 texture_upload_palette(s32,s32),asset_reset_load_steps(void);
void title_pick_variant(void){u8 candidates[16];s32 i=0,base,offset;u8 selected;u8 count=0;u8 previous=title_scene_state.previous;for(;i<9;i++){if(i!=previous){candidates[count++]=i;}}D_0893C00C.seed(D_0893C00C.time());i=D_0893C00C.random(count);{u8 selected=candidates[i];base=title_scene_state.base;title_scene_state.current=selected;}selected=title_scene_state.current;title_scene_state.previous=selected;offset=title_pack_get_offset(selected+2);{s32 addr=(s32)&sprite_resource_table;base+=offset;texture_upload_palette(*(s32*)(addr+0x130),base);}asset_reset_load_steps();}