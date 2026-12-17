typedef struct {char pad[24];s32 *a,*b,*c,*d; s32 pad28,na,nb,nc,nd;char pad3c[40];s32 *ptr;} ObjTables;
s32 gmo_get_bone(ObjTables*p,s32 i){s32 r;i&=4095;r=0;if(p){s32 v=0;if(i<p->na)v=p->a[i];r=v;}return r;}
s32 gmo_get_texture(ObjTables*p,s32 i){s32 r;i&=4095;r=0;if(p){s32 v=0;if(i<p->nd)v=p->d[i];r=v;}return r;}
s32 gmo_get_bone_count(s32*p){s32 r=0;if(p)r=p[11];return r;}
s32 gmo_get_metadata_count(ObjTables*p){s32 r=0;if(p){s32*q=p->ptr;if(q)r=*q;}return r;}