extern void gmo_part_clear_contents(void *);
extern void gmo_clear_owner_links(void *);
extern void gmo_free_pool0(void *);
extern void gmo_free_pool1(void *);
void gmo_part_release(s32 *p) { if(p) { if(--p[5]==0) { gmo_part_clear_contents(p);gmo_clear_owner_links(p);gmo_free_pool0(p); } } }
extern void gmo_mesh_unprepare_draw_list(s32 *,s32);
void gmo_mesh_clear_contents(s32 *p) { if(p) {gmo_mesh_unprepare_draw_list(p,0xffff);p[7]=0;p[0]=0;p[5]=0;p[6]=0;} }
void gmo_mesh_unprepare_draw_list(s32 *p,s32 flags) { if(p) {if(flags&1) {gmo_free_pool1((void*)p[3]);p[3]=0;}} }
s32 gmo_mesh_get_material_id(s32 *p) { return p ? p[4] : 0; }