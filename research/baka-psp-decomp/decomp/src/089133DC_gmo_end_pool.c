typedef struct PoolBlock {struct PoolBlock *next;u16 refs, mask;u8 *end,*cursor;} PoolBlock;
extern PoolBlock *D_08AEA598[3], *D_08AEA5A4[3];
extern void *(*D_08963038[3])(u32);
extern void (*D_08963044[3])(void*);
void gmo_pool_free(s32 pool,void *p){PoolBlock *n,*prev;if(!p)return;prev=0;for(n=D_08AEA5A4[pool];n;n=n->next){if((u32)p>=(u32)n && (u32)p<(u32)n->end){n->refs--;if(n->refs==0){if(prev)prev->next=n->next;else D_08AEA5A4[pool]=n->next;D_08963044[pool](n);}return;}prev=n;}D_08963044[pool](p);}
void *gmo_pool_alloc(s32 pool,u32 size){PoolBlock*n=D_08AEA598[pool];void *result=0;if(size){if(n){size=(size+n->mask)&~n->mask;result=n->cursor;if((u32)(n->cursor+size)<=(u32)n->end){n->cursor+=size;n->refs++;return result;}}result=D_08963038[pool](size);}return result;}
s32 gmo_end_pool(s32 pool){PoolBlock**slot=&D_08AEA598[pool],*n=*slot;s32 r=0;if(n){gmo_pool_free(pool,n);r=n->cursor-(u8*)n;*slot=0;}return r;}
typedef struct { char pad0[0x14]; u32 flags; char pad18[0x10]; s32 *items; char pad2c[0x10]; s32 count; s32 current; f32 value; char pad48[0x14]; s32 sel; } Obj3;
extern s32 D_08956E80;
extern void gmo_motion_set_time(s32, f32);
void gmo_select_motion(Obj3*p,s32 i,f32 f){s32 n=i&0xfff;if(p){s32 v=0;p->current=i;p->value=f;if(n<p->count)v=p->items[n];gmo_motion_set_time(v,0.0f);}}