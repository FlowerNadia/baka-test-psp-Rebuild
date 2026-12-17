typedef struct Collection { u8 pad[0x18]; s32 *a18,*a1c,*a20,*a24; void *p28; s32 n2c,n30,n34,n38; } Collection;
s32 gmo_part_prepare_draw_resources(s32,s32); s32 gmo_texture_prepare_draw_resources(s32,s32);
void gmo_part_unprepare_draw_resources(s32,s32); void gmo_texture_unprepare_draw_resources(s32,s32);
void gmo_bone_update(s32,Collection*,s32); void gmo_material_update(s32,Collection*,s32);
s32 gmo_prepare_draw_resources(Collection*,s32);
s32 gmo_prepare_draw_resources(Collection *p,s32 a) { s32 ok=0,i; if(p) { ok=1; i=0; if(p->n30>0) do { s32 x=p->a1c[i]; i++; ok=gmo_part_prepare_draw_resources(x,a)==0?0:ok; }while(i<p->n30); i=0; if(p->n38>0) do { s32 x=p->a24[i]; i++; ok=gmo_texture_prepare_draw_resources(x,a)==0?0:ok; }while(i<p->n38); } return ok; }
void gmo_unprepare_draw_resources(Collection *p,s32 a) { s32 i; if(p) { i=0; if(p->n30>0) do { s32 x=p->a1c[i]; i++; gmo_part_unprepare_draw_resources(x,a); }while(i<p->n30); i=0; if(p->n38>0) do { s32 x=p->a24[i]; i++; gmo_texture_unprepare_draw_resources(x,a); }while(i<p->n38); } }
void gmo_update_bones_and_materials(Collection *p,s32 a) { s32 i; if(p) { i=0; if(p->n2c>0) do { s32 x=p->a18[i]; i++; gmo_bone_update(x,p,a); }while(i<p->n2c); i=0; if(p->n34>0) do { s32 x=p->a20[i]; i++; gmo_material_update(x,p,a); }while(i<p->n34); } }