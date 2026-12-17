typedef struct {char pad[0x18];void *a18,*a1c,*a20,*a24,*a28;s32 n2c,n30,n34,n38;} Collection;
s32 gmo_grow_pointer_table(void**,s32,s32);
s32 gmo_replace_material(Collection*,s32,s32,s32);
s32 gmo_resize_material_table(Collection *p,s32 n){s32 old,i;if(!p||n<0)return 0;old=p->n34;for(i=n;i<old;i++)gmo_replace_material(p,i,0,0);if(!gmo_grow_pointer_table(&p->a20,old,n))return 0;p->n34=n;return 1;}
typedef struct {char pad[0x14];s32 a,b; s32 *ptr;} SmallObj;
s32 gmo_mesh_get_matrix_index_count(SmallObj*p){s32 r=0;if(p)r=p->b;return r;}
s32 gmo_mesh_get_matrix_indices(SmallObj*p){s32 r=0;if(p)r=p->a;return r;}
s32 gmo_mesh_get_primitive_count(SmallObj*p){s32 r=0;if(p){s32*q=p->ptr;if(q)r=*q;}return r;}