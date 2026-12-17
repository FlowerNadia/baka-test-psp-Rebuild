typedef struct {u8 pad0[9];u8 index;u8 padA[0x47];u8 f51,f52,f53,f54,f55,f56,f57;u16 f58;u8 pad5a[6];f64 values[3];u8 pad78[8];} Entry;
extern Entry D_0896AC30[];
const f64 D_08935160=0.0;
s32 slot_get_anim_mode(u8 a){if(a!=1&&a<7)return D_0896AC30[a].f54;return 0;}
s32 slot_get_speech_mode(u8 a){if(a!=1&&a<7)return D_0896AC30[a].f56;return 0;}
void slot_anim_reset(u8 a){Entry*p;if(a<7){p=&D_0896AC30[a];p->f51=0;p->f52=a;p->f53=a;p->f54=0;p->f55=0;p->f56=0;p->f57=0;p->f58=0;p->values[0]=D_08935160;p->values[1]=D_08935160;p->values[2]=D_08935160;}}
void slot_anim_reset_counters(u8 a,u8 b){s32 off=a*128;u8*base=(u8*)D_0896AC30;Entry*p=(Entry*)(off+(s32)base);if(a!=1&&a<7){if(!p->f54){((Entry*)((off+p->index*8)+base))->values[0]=D_08935160;p->values[2]=D_08935160;}if(!b){*(f64*)(off+(s32)(base+0x60))=D_08935160;*(f64*)(off+(s32)(base+0x68))=D_08935160;*(f64*)(off+(s32)(base+0x70))=D_08935160;p->f54=0;}}}