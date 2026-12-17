typedef struct {char pad[0x18];void *a18,*a1c,*a20,*a24,*a28;s32 n2c,n30,n34,n38;} Collection;
extern s32 gmo_grow_pointer_table(void**,s32,s32);
extern s32 gmo_replace_texture(Collection*,s32,s32,s32);
s32 gmo_resize_texture_table(Collection *p,s32 n){
    s32 old,i;
    if(!p||n<0)return 0;
    old=p->n38;
    for(i=n;i<old;i++)gmo_replace_texture(p,i,0,0);
    if(!gmo_grow_pointer_table(&p->a24,old,n))return 0;
    p->n38=n;
    return 1;
}
