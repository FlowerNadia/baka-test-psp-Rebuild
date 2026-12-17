typedef struct {char pad[0x18];void *a18,*a1c,*a20,*a24,*a28;s32 n2c,n30,n34,n38;} Collection;
s32 gmo_grow_pointer_table(void**,s32,s32);s32 gmo_replace_part(Collection*,s32,s32,s32);
s32 gmo_resize_part_table(Collection *p,s32 n){s32 old,i;if(!p||n<0)return 0;old=p->n30;for(i=n;i!=old && i<old;++i)gmo_replace_part(p,i,0,0);if(!gmo_grow_pointer_table(&p->a1c,old,n))return 0;p->n30=n;return 1;}