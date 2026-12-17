typedef struct { s32 pad[6]; s32 flags; s32 pad2[21]; s32 v[4]; } Obj166;
s32 gmo_bone_get_skin_bone_ids(s32 *p) { if(!p) return 0; return p[9]; }
s32 gmo_bone_get_skin_matrices(s32 *p) { if(!p) return 0; return p[10]; }
void gmo_bone_set_pivot(Obj166 *p,s32 *q) { if(p) { p->v[0]=q[0]; p->flags|=0x80; p->v[1]=q[1]; p->v[2]=q[2]; p->v[3]=q[3]; } }
s32 *gmo_bone_get_pivot(s32 *p) { s32 *r=0; if(p) r=(p[6]&0x80)?p+28:0; return r; }