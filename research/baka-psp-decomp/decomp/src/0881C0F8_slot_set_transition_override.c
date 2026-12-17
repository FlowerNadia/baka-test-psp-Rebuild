extern u8 D_0896AC30[], D_0896B000[], D_089350F0[];
void libc_copy_bytes(void*,const void*,u32);
void slot_anim_reset(u8);
void slot_set_transition_override(u8 a,u8 b){if(a<7)D_0896AC30[a*128+0x4e]=b;}
u8 slot1_lookup_palette_param(u16 a){u8 b;if(a>=105)return 0;b=D_089350F0[a];if(b==255)return 0;return b;}
void slot_buffer_load(u8 a,u8 b,void*p){libc_copy_bytes(p,D_0896B000+a*0x1060+b*0x830,0x830);}
static inline void reset_a(u8 a){if(a<7){u8*p=D_0896AC30+a*128;*(f32*)(p+0x38)=0.f;p[0x3c]=0;p[0x3d]=0;}}
static inline void reset_b(u8 a){if(a<7){u8*p=D_0896AC30+a*128+8;*(f32*)(p+0x38)=0.f;p[0x3c]=0;p[0x3d]=0;}}
void slot_record_clear(u8 a){if(a<7){u8*p=D_0896AC30+a*128;*(u16*)(p+0xc)=65535;*(u16*)(p+0xe)=65535;*(s32*)(p+0x10)=0;*(s32*)(p+0x14)=0;*(u16*)(p+0x26)=65535;*(u16*)(p+0x24)=65535;*(u16*)(p+0x28)=65535;*(u16*)(p+0x2a)=65535;p[0x2f]=255;*(s16*)(p+0x32)=0;reset_a(a);reset_b(a);slot_anim_reset(a);}}
