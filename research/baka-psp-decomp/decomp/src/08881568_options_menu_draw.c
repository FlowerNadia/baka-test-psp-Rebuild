typedef struct{u16 id;s16 x;} Rec;
typedef struct{s16 x,y,p4,p6,dx,dy,pC,pE;} Layout;
typedef struct{u8 pad[0xb2],selected,pb3[0x31];s32 resource;} UI;
extern UI options_scene_state;extern Layout options_row_layouts[];extern Rec options_label_parts[];
extern s32 sprite_resource_table[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(s32,s32,s32),options_draw_row_background(u8,s32,s16,s16,s32);
extern void sprite_draw_id_at(u16,s16,s16,s32,s32),sprite_draw_id_uv_offset_at(u16,s32,s16,s16,s32,s32);
void options_menu_draw(u8 a,s16 x,s16 y,s32 z){
Rec *base,*p;Layout*l;s32 off,i,flags;u8 selected;
sprite_set_active_resource(12);texture_bind_with_offsets(sprite_resource_table[48]+12,0,0);options_draw_row_background(a,0,x,y,z);
l=(Layout*)(a*16+(u32)options_row_layouts);selected=options_scene_state.selected;off=a*12;base=options_label_parts;
if(a==selected){s16 lx=l->x,ly=l->y;s32 res=options_scene_state.resource;sprite_draw_id_at((res+2)&65535,(s16)(x+lx),(s16)(y+ly),65535,z);}
i=0;p=(Rec*)(off+(u32)base);
do{u16 id=p->id;if(id<80){s16 dx=p->x+l->dx;flags=0;if(a==options_scene_state.selected)flags=0x100000;sprite_draw_id_uv_offset_at(id,flags,(s16)(x+dx),(s16)(y+l->dy),65535,z);}i++;p++;}while(i<3);
}