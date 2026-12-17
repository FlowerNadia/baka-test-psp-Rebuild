/* Hypothesis: case0-first switch reverses clamp branch to bnez; nested byte helper supplies redundant second argument mask. */
typedef struct {s8 a,b,c,pad;s16 d,e,f,g;} Small;
void toggle_state_init(Small*p,s16 a,u16 b,s8 c,s8 d){s16 n;if(p){p->a=0;p->f=0;n=0;if(c)n=a;p->d=n;p->e=a;p->g=b;p->c=c;p->b=d;}}
extern s32 blc_load_cached_step(s32);extern void blc_entry_attach(s32,s32,void*,s32);
extern u8 D_08958B20[],D_08972968[];
static inline u8 byte_copy(u8 a){return a;}
static inline s32 clamp_kind(u8 a){u8 b=byte_copy(a);switch(a<9){case 0:return 0;default:return b;}}
s32 blc_load_character_step(u8 a,u16 b,u8 c){s32 n=clamp_kind(a);if(blc_load_cached_step(n)){blc_entry_attach(n,b,D_08958B20+((s32)a<<5),c);D_08972968[b+4]=a;return 1;}return 0;}
extern void sprite_set_pos_color(s16,s16,s32,s32),sprite_draw_horizontal_strip(s32,s32),sprite_set_pos_alpha_rgb(s16,s16,s32,s32,u32);
void sprite_draw_horizontal_strip_at(u16 a,u16 b,u16 c,u16 d,s32 e,s32 f){sprite_set_pos_color((s16)b,(s16)c,e,f);sprite_draw_horizontal_strip(a,d);}
void sprite_draw_strip_zero_tinted_u16(u16 a,u16 b,u16 c,s32 d,s32 e,u8 f){u32 color=0x808080;if(f==1)color=0xffffff;sprite_set_pos_alpha_rgb((s16)a,(s16)b,d,e,color);sprite_draw_horizontal_strip(0,c&65535);}
