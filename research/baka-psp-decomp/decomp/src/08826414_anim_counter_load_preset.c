typedef struct{u32 v[4];s8 a;u8 b;u16 c;} Preset;
extern Preset anim_counter_presets[];
extern void libc_copy_bytes(void*,const void*,u32);
extern void memset(void*,s32,u32);
void anim_counter_load_preset(Preset*p,u8 i,u8 all){Preset*q;if(i<17){q=&anim_counter_presets[i];if(!all)goto partial;libc_copy_bytes(p,q,20);return;}memset(p,0,20);return;partial:p->v[0]=q->v[0];p->a=q->a;p->b=q->b;}