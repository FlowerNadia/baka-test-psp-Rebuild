extern u8 D_0896AC30[], D_0896B000[], D_089350F0[];
void libc_copy_bytes(void*,const void*,u32);
void slot_anim_reset(u8);
void slot_set_transition_override(u8 a,u8 b){if(a<7)D_0896AC30[a*128+0x4e]=b;}
u8 slot1_lookup_palette_param(u16 a){u8 b;if(a<105){b=D_089350F0[a];if(b!=255)return b;}return 0;}
void slot_buffer_load(u8 a,u8 b,void*p){libc_copy_bytes(p,D_0896B000+(a*0x1060+b*0x830),0x830);}
typedef struct {u8 pad[12];u16 c,e;s32 n10,n14;u8 p18[12];u16 n24,n26,n28,n2a;u8 p2c[3],n2f;u16 n30,n32;u8 p34[4];f32 n38;u8 n3c,n3d;} State;
static inline void reset_a(u8 a){if(a<7){State*p=(State*)(D_0896AC30+a*128);p->n38=0.f;p->n3c=0;p->n3d=0;}}
static inline void reset_b(u8 a){if(a<7){s32 offset=a*128;offset+=8;State*p=(State*)(offset+(u32)D_0896AC30);p->n38=0.f;p->n3c=0;p->n3d=0;}}
static inline void resets(u8 a){reset_a(a);reset_b(a);}
void slot_record_clear(u8 a){if(a<7){u16 invalid=65535;State*p=(State*)(D_0896AC30+a*128);p->c=invalid;p->e=invalid;p->n10=0;p->n14=0;p->n26=invalid;p->n24=invalid;p->n28=invalid;p->n2a=invalid;p->n2f=255;p->n32=0;resets(a);slot_anim_reset(a);}}