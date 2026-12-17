typedef struct{u8 pad[0x28];s32 *slots;u8 gap[0x10];s32 count;} Slots;
extern s32 gmo_motion_retain_or_clone(s32,s32);
extern void gmo_motion_release(s32);
s32 gmo_replace_motion(Slots*p,s32 idx,s32 a,s32 b){s32 i=idx&0xfff;s32 r=0;if(!p)goto done;if(i>=p->count)goto done;{s32 old=p->slots[i];s32 v=gmo_motion_retain_or_clone(a,b);gmo_motion_release(old);p->slots[i]=v;r=v;}done:return r;}