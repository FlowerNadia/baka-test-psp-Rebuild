typedef struct {char pad[20];u32 flags;char pad18[68];s32 sel;} Obj3;extern s32 D_08956E80;
void gmo_set_model_color_multiplier(Obj3*p,s32 i){if(p){p->sel=i;if(i!=D_08956E80){p->flags|=8;return;}p->flags=(p->flags & 7) | ((p->flags >> 4) << 4);}}
void *gmo_get_model_vector_pair(Obj3*p){if(!p)return 0;if(!(p->flags&1))return 0;return (char*)p+0xb0;}
void *gmo_get_vertex_transform(Obj3*p){if(!p)return 0;if(!(p->flags&2))return 0;return (char*)p+0xd0;}
extern void gmo_update_bones_and_materials(void*,s32);void gmo_update_all_bones_and_materials(void*p){gmo_update_bones_and_materials(p,65535);}