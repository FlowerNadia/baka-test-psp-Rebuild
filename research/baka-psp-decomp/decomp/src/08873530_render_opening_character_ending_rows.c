extern u8 *asset_shared_scratch;extern s32 font18_bitmap_base;
typedef struct {u8 pad[0x2CF];u8 id;u8 gap[0x33C];s8 delta;} St735;
extern St735 extras_menu_state;extern u8 D_00048000[],D_00048800[],D_00049000[];extern s32 sprite_resource_table[],opening_character_ending_strings[];
extern void clear_menu_text_scratch(void);extern s32 extras_ending_get_scenario_id(s32,u8);extern s32 extras_offset_index(u8,s8,s32);extern u16 *glyph_copy_measure(void*,u16*,s32,s32,s32);extern void font_render_to_texture(void*,s32,s32,s32,void*,s32,s32,s32);
void render_opening_character_ending_rows(void){St735*state;u16*p=(u16*)(asset_shared_scratch+0x48800);u16*end;s32 id,i,n,delta,n2;u8 cur;u8 index;
clear_menu_text_scratch();state=&extras_menu_state;id=(u8)extras_offset_index(state->id,-2,11);i=0;
do{n=11;index=(u8)id;if(extras_ending_get_scenario_id(0,index)<85)n=id;end=glyph_copy_measure(asset_shared_scratch+(u32)D_00048000,p,opening_character_ending_strings[n],15,1);*end=0xFFFE;p=end+1;id=(u8)extras_offset_index(index,1,11);i++;}while(i<5);
index=state->id;delta=2;if(state->delta>0)delta=-2;id=(u8)extras_offset_index(index,(s8)(delta-state->delta),11);n2=11;if(extras_ending_get_scenario_id(0,(u8)id)<85)n2=id;end=glyph_copy_measure(asset_shared_scratch+(u32)D_00048000,p,opening_character_ending_strings[n2],15,1);*end=0xFFFE;end++;*end=0xFFFF;
font_render_to_texture(asset_shared_scratch+0x48800,sprite_resource_table[0x170/4],0,0,asset_shared_scratch+(u32)D_00049000,font18_bitmap_base,18,0);}
