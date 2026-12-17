typedef struct{char pad[0x28];void*e;s32 a,b,c,d,ne;}Obj;
extern s32 gmo_grow_pointer_table(void**,s32,s32),gmo_replace_motion(Obj*,s32,s32,s32);
s32 gmo_resize_motion_table(Obj*p,s32 n){s32 old,i;if((p==0)|(n<0))return 0;old=p->ne;for(i=n;i<old;i++)gmo_replace_motion(p,i,0,0);if(!gmo_grow_pointer_table(&p->e,old,n))return 0;p->ne=n;return 1;}