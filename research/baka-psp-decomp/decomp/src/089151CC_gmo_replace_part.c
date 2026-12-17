typedef struct {char pad[0x1c]; s32 *items; char pad20[0x10]; s32 count;} Table;
extern s32 gmo_part_retain(s32,s32);extern void gmo_part_release(s32);
s32 gmo_replace_part(Table*p,s32 i,s32 a,s32 b){s32 idx=i&4095; s32 r=0;if(!p)goto done;if(idx>=p->count)goto done;{s32 old=p->items[idx];s32 n=gmo_part_retain(a,b);gmo_part_release(old);p->items[idx]=n;r=n;}done:return r;}