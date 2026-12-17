typedef struct {u8 p0[4],mode,p5,variant,p7[2],flag,pA[19],option,p1e[22],active,copy,p36,count,nine,p39[11],ids[4],slots[4],anim[48],timer[20];} State797;
extern State797 setup_scene_state;extern u8 *asset_shared_scratch;extern s32 sprite_resource_table[];extern u8 D_00048000[],D_0004801C[],D_0004881C[],D_0001081C[];
extern void memset(void*,s32,u32);
extern s32 setup_lookup_help_text(s32,u8);extern u16 *glyph_copy_measure(void*,void*,s32,s32,s32);
extern s32 resource_get_slice_ptr(s32);extern void font_render_to_texture(void*,s32,s32,s32,void*,s32,s32,s32);
extern void sceKernelDcacheWritebackRange(void*,u32);extern void setup_set_character_animation(u8,s32);extern void setup_reset_character_animations(void);
extern void anim_counter_load_preset(void*,s32,s32);extern void choice_anim_set_amplitude(s32);extern void choice_items_init_wave(void*,u8,s32,s32,s32);
void setup_init_character_panel(void){
State797 *s=&setup_scene_state;s32 i;void *a,*b,*c; s32 data;u16 *out;
memset(&s->active,0,92);s->nine=9;s->copy=s->variant;
if(s->mode==0){
s->count=1;b=asset_shared_scratch+(u32)D_0004801C;
memset(asset_shared_scratch+(u32)D_00048000,0,(u32)D_0001081C);
a=asset_shared_scratch+(u32)D_00048000;
out=glyph_copy_measure(a,b,setup_lookup_help_text(4,s->copy),100,0);
*out++=65534;*out=65535;
a=asset_shared_scratch+(u32)D_0004801C;c=asset_shared_scratch+(u32)D_0004881C;data=sprite_resource_table[0x1B0];
font_render_to_texture(a,data,0,0,c,resource_get_slice_ptr(9),14,0);
sceKernelDcacheWritebackRange(asset_shared_scratch+(u32)D_0004881C,65536);
}else if(s->mode==1)s->count=s->option+2;
i=0;do{s->ids[i]=255;s->slots[i]=255;i++;}while(i<4);
if(s->flag==1){i=0;do{setup_set_character_animation((u8)i,0);i++;}while(i<9);}else setup_reset_character_animations();
anim_counter_load_preset(s->timer,5,1);choice_anim_set_amplitude(204);choice_items_init_wave(s->anim,s->count,8,0,0);s->active=0;
}