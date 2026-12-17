typedef s32 s32a __attribute__((__may_alias__));
typedef u64 u64a __attribute__((__may_alias__));
typedef void *pvoida __attribute__((__may_alias__));
typedef struct {s32a a,b;} __attribute__((__may_alias__)) Pair;
typedef struct {s32a a,b; Pair list[3]; u8 pad[0x13c-0x20];s32a x13c,x140,x144;u64a x148,x150;s32a x158,x15c,x160,x164;pvoida cb1,cb2,self;u8 state[20];s32a x188,x18c,x190,x194,x198,x19c,x1a0,x1a4;u64a x1a8;} __attribute__((__may_alias__)) Obj;
extern volatile s32 cpk_default_allocator; extern s32a cpk_default_allocator_storage[5];
extern void cpk_mount_alloc_work(void);extern void cpk_mount_free_work(void);extern s32 cri_heap_create_internal(s32,s32,s32);extern void cpk_configure_allocator(void*,void*,s32,s32,s32);extern void cri_fs_get_mount_config(s32,void*);
void *cpk_mount_init(Obj *p,s32 a,s32 b) {
s32a info[7]; s32 i, v;
p->a=0;
for(i=0;i<3;i++){p->list[i].a=0;p->list[i].b=0;}
p->x148=0;p->x150=0;
p->cb1=cpk_mount_alloc_work;p->cb2=cpk_mount_free_work;
p->b=0;p->x158=0;p->x13c=0;p->x18c=0;p->self=p;
if(__builtin_expect(a!=0,1)){
v=cri_heap_create_internal(a,b,2);*(volatile s32*)&p->x160=v;*(volatile s32*)&p->x164=v?b:0;
if(cpk_default_allocator){cpk_configure_allocator(&p->x188,p->state,cpk_default_allocator_storage[0],cpk_default_allocator_storage[2],cpk_default_allocator_storage[1]);}
else{cpk_configure_allocator(&p->x188,p->state,0,0,0);}
}else{
p->x160=0;p->x164=0;
cpk_configure_allocator(&p->x188,p->state,cpk_default_allocator_storage[0],cpk_default_allocator_storage[2],cpk_default_allocator_storage[1]);
}
cri_fs_get_mount_config(0,info);
p->x194=1;p->x1a8=0;p->x190=info[6];p->x198=0;p->x19c=0;p->x1a0=0;return p;}