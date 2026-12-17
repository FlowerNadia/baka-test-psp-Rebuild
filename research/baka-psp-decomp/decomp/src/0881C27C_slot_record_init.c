extern void slot_banks_set_base(s32),slots_state_init(s32,s32,s32,s32),texture_bind_direct(void*,s32,s32);
extern u8 D_08958030[];
typedef struct{u8 p0[8];u8 a,b;u16 pA,c,d;u8 p10[8];s32 e,f,g;u16 i,j;u8 p28[7];u8 k;u8 p30[4];s32 l;f32 m;u8 n,o;u8 p3E[66];} R128;
extern R128 D_0896AC30[];
void slots_init_with_bank_base(s32 a,s32 b,s32 c,s32 d){slots_state_init(a&255,b&255,c,d&255);slot_banks_set_base(c);}
void slot_bind_bank_texture(s32 a,s32 b,s32 c,s32 d){s32 i=a&255,j=b&255;if(i<7)texture_bind_direct(i*72+j*36+D_08958030,c,d);}
void slot_bind_selected_texture(s32 a,s32 b,s32 c){s32 i=a&255;slot_bind_bank_texture(i,D_0896AC30[i].b,b,c);}
static inline void clear(s32 a,s32 off){s32 i=a&255;if(i<7){s32 n=i*128+off;R128*p=(R128*)(n+(s32)D_0896AC30);p->m=0.0f;p->n=0;p->o=0;}}
void slot_record_init(s32 a){s32 i=a&255;if(i<7){R128*p=&D_0896AC30[i];p->a=0;p->b=1;p->c=65535;p->d=65535;p->l=256;{s32 fill=255;p->e=fill;p->f=0;p->g=0;p->k=fill;}p->j=65535;p->i=65535;clear(i&255,0);clear(i&255,8);}}