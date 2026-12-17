typedef struct {u8 pad[24];u32 flags;u8 pad2[32];s32 start;u32 a,b;u32 color[6];f32 factor;} Obj;
typedef struct {s32 a,b,c,d,e,f;u32 g,h;} Entry;
extern Entry D_08956C18[];
extern void gmo_set_material_colors(u32*,u32*,u32*,f32);
extern void gmo_set_blend_function(s32,s32,s32);
extern void gmo_set_render_flag_layer(s32,u32,u32);
extern void gmo_set_uv_transform_layer(s32,s32);
extern void gmo_set_texture_projection_layer(s32,s32,s32);
extern void gmo_texture_bind_for_pass(s32,s32);
s32 gmo_material_apply_implicit_pass(Obj *obj,s32 unused,s32 index){
 s32 mode=130;u32 flags=obj->flags;s32 n;Entry *ent;s32 a,b,c;u32 *colors; u32 color;
 if(index>=0){n=index-obj->start;if(n<0)return 0;mode=0;
 if(flags&0x40000){mode=n?0:132;n--;}
 if(flags&0x100000){if(!n)mode=134;}
 if(!mode)return 0;}
 ent=(Entry*)((char*)D_08956C18-0x1040)+(mode);
 a=ent->a;b=ent->b;c=ent->c;
 if(mode==130){if(!(flags&8))b=4;if(!(flags&2))c=2;}
 colors=obj->color;
 color=*(volatile u32*)((u32)colors+(b<<2));color=__builtin_allegrex_ins(color,0,0,24);if(!color)return 0;
 gmo_set_material_colors(&colors[a],&colors[b],&colors[c],obj->factor);
 gmo_set_blend_function(ent->d,ent->e,ent->f);
 gmo_set_render_flag_layer(1,ent->g|obj->a,ent->h|(obj->b&~ent->g));
 gmo_set_uv_transform_layer(1,0);gmo_set_texture_projection_layer(1,0,0);gmo_texture_bind_for_pass(0,mode);
 return mode;
}