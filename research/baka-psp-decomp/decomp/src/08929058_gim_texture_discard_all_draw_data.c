/* identical to gmo_prepare_all_draw_resources (matched), with its names changed by decompdecomp */
typedef struct Collection { u8 pad[0x18]; s32 *a18,*a1c,*a20,*a24; void *p28; s32 n2c,n30,n34,n38; } Collection;
s32 gmo_part_prepare_draw_resources(s32,s32); s32 gmo_texture_prepare_draw_resources(s32,s32);
void gmo_part_unprepare_draw_resources(s32,s32); void gmo_texture_unprepare_draw_resources(s32,s32);
void gmo_bone_update(s32,Collection*,s32); void gmo_material_update(s32,Collection*,s32);
s32 gim_texture_discard_draw_data(Collection*,s32);
s32 gim_texture_discard_all_draw_data(Collection *p) { return gim_texture_discard_draw_data(p,65535); }
s32 gim_texture_discard_draw_data(Collection *p,s32 a) { s32 ok=0,i; if(p) { ok=1; for(i=0;i<p->n30;i++) if(!gmo_part_prepare_draw_resources(p->a1c[i],a)) ok=0; for(i=0;i<p->n38;i++) if(!gmo_texture_prepare_draw_resources(p->a24[i],a)) ok=0; } return ok; }
void gmo_unprepare_draw_resources(Collection *p,s32 a) { s32 i; if(p) { for(i=0;i<p->n30;i++) gmo_part_unprepare_draw_resources(p->a1c[i],a); for(i=0;i<p->n38;i++) gmo_texture_unprepare_draw_resources(p->a24[i],a); } }
void gmo_update_bones_and_materials(Collection *p,s32 a) { s32 i; if(p) { for(i=0;i<p->n2c;i++) gmo_bone_update(p->a18[i],p,a); for(i=0;i<p->n34;i++) gmo_material_update(p->a20[i],p,a); } }