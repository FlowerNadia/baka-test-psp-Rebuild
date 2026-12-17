typedef struct Rec { u32 x; u16 a,b,c,d,n,pad; s32 off; } Rec;
typedef struct Obj {u8 pad[0x3c];s32 z;u8 p[0x14];Rec **list;s32 count,index;} Obj;
typedef struct Pair {u16 id;s16 value;} Pair;
void gim_anim_set_time_range(Obj*,f32,f32);
void gim_anim_set_speed(Obj*,f32);
void gim_anim_set_looping(Obj*,u16);
void gim_anim_apply_channel(Obj*,u16,f32);
void gim_anim_select_track(Obj*p,s32 index) { s32 i;Rec*r;Pair*q; if(p && (p->index=index,p->z=0,index>=0)) {if(index<p->count) {i=0;r=p->list[index];gim_anim_set_time_range(p,(f32)r->a,(f32)r->b);gim_anim_set_speed(p,(f32)r->c);gim_anim_set_looping(p,r->d);q=(Pair*)((u8*)r+r->off);for(i=0;i<r->n;i++,q++){gim_anim_apply_channel(p,q->id,(f32)q->value);}}}}