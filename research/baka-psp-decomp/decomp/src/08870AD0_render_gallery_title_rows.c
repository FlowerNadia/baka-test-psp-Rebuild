extern u8 D_00048800[],D_00048000[],D_00049000[];typedef struct {u8 pad[0x48000];u8 scratch[0x800];u16 text[0x400];u8 out[1];} Buf70;extern Buf70 *asset_shared_scratch;extern s32 font18_bitmap_base;typedef struct {u8 pad[0x27];u8 selected;u8 pad2[0x5e4];s8 scroll;} UI70;extern UI70 extras_menu_state;extern u8 extras_gallery_owned_counts[];extern u16 *gallery_title_strings[];extern s32 sprite_resource_table[];
extern void clear_menu_text_scratch(void);extern s32 extras_offset_index(u8,s8,s32);
extern u16 *glyph_copy_measure(void*,u16*,u16*,s32,s32);
extern void font_render_to_texture(void*,s32,s32,s32,void*,s32,s32,s32);
void render_gallery_title_rows(void){u16 *p=(u16*)(asset_shared_scratch->text);s32 index,i,delta,chosen;u8 selected;s8 scroll;u8 k,tmp;
clear_menu_text_scratch();index=extras_offset_index(extras_menu_state.selected,-2,20)&255;i=0;
do{k=20;tmp=index;if(extras_gallery_owned_counts[index]>0)k=tmp;p=glyph_copy_measure(((u8*)asset_shared_scratch+(u32)D_00048000),p,gallery_title_strings[k],15,1);*p=0xfffe;p++;index=extras_offset_index(tmp,1,20)&255;i++;}while(i<5);
tmp=extras_menu_state.selected;scroll=extras_menu_state.scroll;delta=2;if(scroll>0)delta=-2;
index=(u8)extras_offset_index(tmp,(s8)(delta-scroll),20);
chosen=20;if(extras_gallery_owned_counts[index]>0)chosen=index&255;
p=glyph_copy_measure(((u8*)asset_shared_scratch+(u32)D_00048000),p,gallery_title_strings[chosen],15,1);*p=0xfffe;p++;*p=0xffff;
font_render_to_texture(asset_shared_scratch->text,sprite_resource_table[0x170/4],0,0,((u8*)asset_shared_scratch+(u32)D_00049000),font18_bitmap_base,18,0);}
