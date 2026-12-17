extern u8 D_0004801C[],D_00048000[],D_0004881C[],D_0001081C[];

typedef struct {u8 z,phase,p2,flag3,mode,p5,selected,p7[45];u8 state,cursor;u8 selection[0x16];u8 anim[100];} Menu;
extern Menu setup_scene_state;
extern u8 system_save_live[];
extern struct {u8 pad[0x6c0];void *asset;} sprite_resource_table;
extern u8 *asset_shared_scratch;
extern s32 (*pad_api[])(s32);
extern void choice_anim_set_amplitude(s32),choice_items_init_wave(void*,s32,s32,s32,s32),sound_play_rotating_effect(s32),voice_play_group_for_character(s32,s32),setup_undo_character(void),setup_set_character_animation(s32,s32);
extern s32 wave_items_step(void*,s32),character_unlock_requirements_met(s32,void*),setup_character_is_selected(s32),blc_entry_has_anim_result(s32);
extern void memset(void*,s32,s32),font_render_to_texture(void*,void*,s32,s32,void*,s32,s32,s32),sceKernelDcacheWritebackRange(void*,s32);
extern s32 setup_lookup_help_text(s32,s32),resource_get_slice_ptr(s32);
extern u16 *glyph_copy_measure(void*,void*,s32,s32,s32);

u8 setup_character_input_tick(void){
 s32 keys=pad_api[4](0);
 u8 invalid=0; s32 changed=0,i;
 u8 next,old,cursor;
 u8 *p,*q,*r; void *asset;u16 *end;
 switch(setup_scene_state.state){
 case 0:setup_scene_state.state=1;
 done:return 0;
 case 1:
 choice_anim_set_amplitude(204);if(wave_items_step(setup_scene_state.anim,0))setup_scene_state.state=2;goto done;
 case 2:
 if(keys&0x2000){
 for(i=0;i<setup_scene_state.selection[0];i++)if(setup_scene_state.selection[i+14]==setup_scene_state.cursor)invalid=1;
 if(character_unlock_requirements_met(setup_scene_state.cursor,system_save_live+0x15d8)==0)invalid=1;
 if(invalid!=changed+1){
 old=setup_scene_state.selection[0];
 cursor=setup_scene_state.cursor;
 q=(u8*)((u32)cursor+(u32)&setup_scene_state);
 p=(u8*)((u32)old+(u32)&setup_scene_state);
 s32 nextCount=old+1;
 setup_scene_state.selection[0]=nextCount;
 setup_scene_state.selection[old+14]=cursor;
 setup_scene_state.selection[cursor+18]=old;
 if(setup_scene_state.selection[0]>=setup_scene_state.selection[1]){
 setup_scene_state.selection[0]=setup_scene_state.selection[1];setup_scene_state.state=4;setup_scene_state.selection[4]=1;
 }
 setup_set_character_animation(setup_scene_state.cursor,5);
 sound_play_rotating_effect(0);voice_play_group_for_character(0x49,setup_scene_state.cursor);
 }else sound_play_rotating_effect(3);
 }else if(keys&0x4000){
 if(setup_scene_state.mode){
 if(setup_scene_state.selection[0]==0){
 choice_anim_set_amplitude(204);choice_items_init_wave(setup_scene_state.anim,setup_scene_state.selection[1],8,1,0);
 setup_scene_state.state=3;
 }else setup_undo_character();
 sound_play_rotating_effect(1);
 }
 }else if(keys&0x80){
 next=setup_scene_state.cursor;
 if((s32)next%3)next--;else next+=2;
 setup_scene_state.cursor=next;
 changed=1;sound_play_rotating_effect(2);
if(character_unlock_requirements_met(setup_scene_state.cursor,system_save_live+0x15d8)){
 if(setup_scene_state.mode==0)voice_play_group_for_character(0x47,setup_scene_state.cursor);
 else if(!setup_character_is_selected(setup_scene_state.cursor))voice_play_group_for_character(0x48,setup_scene_state.cursor);
}
 }else if(keys&0x20){
 next=setup_scene_state.cursor;
 if((s32)next%3<2)next++;else next-=2;
 setup_scene_state.cursor=next;
 changed=1;sound_play_rotating_effect(2);
if(character_unlock_requirements_met(setup_scene_state.cursor,system_save_live+0x15d8)){
 if(setup_scene_state.mode==0)voice_play_group_for_character(0x47,setup_scene_state.cursor);
 else if(!setup_character_is_selected(setup_scene_state.cursor))voice_play_group_for_character(0x48,setup_scene_state.cursor);
}
 }else if(keys&0x10){
 next=setup_scene_state.cursor;
 if(next>=3)next-=3;else next+=6;
 setup_scene_state.cursor=next;
 changed=1;sound_play_rotating_effect(2);
if(character_unlock_requirements_met(setup_scene_state.cursor,system_save_live+0x15d8)){
 if(setup_scene_state.mode==0)voice_play_group_for_character(0x47,setup_scene_state.cursor);
 else if(!setup_character_is_selected(setup_scene_state.cursor))voice_play_group_for_character(0x48,setup_scene_state.cursor);
}
 }else if(keys&0x40){
 next=setup_scene_state.cursor;
 if(next<6)next+=3;else next-=6;
 setup_scene_state.cursor=next;
 changed=1;sound_play_rotating_effect(2);
if(character_unlock_requirements_met(setup_scene_state.cursor,system_save_live+0x15d8)){
 if(setup_scene_state.mode==0)voice_play_group_for_character(0x47,setup_scene_state.cursor);
 else if(!setup_character_is_selected(setup_scene_state.cursor))voice_play_group_for_character(0x48,setup_scene_state.cursor);
}
 }
 if(changed && setup_scene_state.mode==0){
 p=asset_shared_scratch+(s32)D_0004801C;
 memset(asset_shared_scratch+(s32)D_00048000,0,(s32)D_0001081C);
 q=asset_shared_scratch+(s32)D_00048000;
 end=glyph_copy_measure(q,p,setup_lookup_help_text(4,setup_scene_state.cursor),100,0);
 *end++=65534;*end++=65535;
 p=asset_shared_scratch+(s32)D_0004801C;r=asset_shared_scratch+(s32)D_0004881C;
 asset=sprite_resource_table.asset;
 font_render_to_texture(p,asset,0,0,r,resource_get_slice_ptr(9),14,0);
 sceKernelDcacheWritebackRange(asset_shared_scratch+(s32)D_0004881C,65536);
 }goto done;
 case 3:
 choice_anim_set_amplitude(204);
 if(wave_items_step(setup_scene_state.anim,0)){
 setup_scene_state.flag3=1;setup_scene_state.state=0;setup_scene_state.phase=2;setup_scene_state.selected=setup_scene_state.cursor;
 }goto done;
 case 4:
 if(blc_entry_has_anim_result(setup_scene_state.selection[setup_scene_state.selection[1]+13])){setup_scene_state.selection[3]=0;setup_scene_state.state=5;}goto done;
 case 5:
 setup_scene_state.selection[3]++;
 if(setup_scene_state.selection[3]>=61){setup_scene_state.selection[3]=0;setup_scene_state.selected=0;setup_scene_state.state=6;}goto done;
default:
 setup_scene_state.state=0;
 if(setup_scene_state.mode!=0)return 1;
 setup_scene_state.phase=9;
 return 1;
}
}