typedef struct {u8 pad0[0x17b];u8 selected;u8 pad17c[4];u16 item;u8 pad182[0x11f];u8 saved;u8 pad2a2[0x36a];s8 offset;} MenuState75;
typedef struct {u8 pad[0x170];s32 text;} MenuResources75;
extern MenuState75 extras_menu_state;
extern MenuResources75 sprite_resource_table;
extern s32 asset_shared_scratch;extern s32 font18_bitmap_base;extern s32 track_title_strings[];extern u16 track_slot_values[];
extern u8 D_00048800[],D_00048000[],D_00049000[];
extern void clear_menu_text_scratch(void*);
extern s32 extras_offset_index(u8,s8,s32);
extern u16 *glyph_copy_measure(void*,u16*,s32,s32,s32);
extern void font_render_to_texture(void*,s32,s32,s32,void*,s32,s32,s32);
static inline u16 *setup75(void*base,s32 offset){u16*p=(u16*)((s32)base+offset);clear_menu_text_scratch((void*)offset);return p;}
void render_track_title_rows(void){
u16 *out; s32 index,i,step,choice;u8 selected; s8 offset;
out=setup75((void*)asset_shared_scratch,0x48800);
if(extras_menu_state.item<10)out=glyph_copy_measure((u8*)asset_shared_scratch+(u32)D_00048000,out,track_title_strings[extras_menu_state.item],20,1);
*out++=0xfffe;
extras_menu_state.saved=((u8*)asset_shared_scratch+(u32)D_00048000)[4];
index=extras_offset_index(extras_menu_state.selected,-3,10)&255;
i=0;do{
if(track_slot_values[index]<10)out=glyph_copy_measure((u8*)asset_shared_scratch+(u32)D_00048000,out,track_title_strings[index],20,1);
else out=glyph_copy_measure((u8*)asset_shared_scratch+(u32)D_00048000,out,track_title_strings[10],20,1);
*out++=0xfffe;
index=extras_offset_index(index&255,1,10)&255;
i++;
}while(i<7);
selected=extras_menu_state.selected;offset=extras_menu_state.offset;
step=3;if(offset>0)step=-3;
index=extras_offset_index(selected,(s8)(step-offset),10)&255;
choice=10;if(track_slot_values[index]<10)choice=index;
out=glyph_copy_measure((u8*)asset_shared_scratch+(u32)D_00048000,out,track_title_strings[choice],20,1);
*out++=0xfffe;*out=0xffff;
font_render_to_texture((u8*)asset_shared_scratch+0x48800,sprite_resource_table.text,0,0,(u8*)asset_shared_scratch+(u32)D_00049000,font18_bitmap_base,18,0);
}
