typedef struct {char pad[20];u32 flags;char pad18[68];s32 sel;} Obj3;extern s32 D_08956E80;
void gmo_set_model_color_multiplier(Obj3*p,s32 i){if(p){p->sel=i;if(i!=D_08956E80){p->flags|=8;return;}p->flags&=~8;}}
void *gmo_get_model_vector_pair(Obj3*p){void*r=0;if(p)r=(p->flags&1)?(char*)p+0xb0:0;return r;}
void *gmo_get_vertex_transform(Obj3*p){void*r=0;if(p)r=(p->flags&2)?(char*)p+0xd0:0;return r;}
extern void gmo_update_bones_and_materials(void*,s32);void gmo_update_all_bones_and_materials(void*p){gmo_update_bones_and_materials(p,65535);}