typedef struct {s8 a,b,c,pad;s16 d,e,f,g;} Small;
void toggle_state_init(Small*p,s16 a,u16 b,s8 c,s8 d){s16 n;if(p){p->a=0;p->f=0;n=0;if(c)n=a;p->d=n;p->e=a;p->g=b;p->c=c;p->b=d;}}
extern s32 blc_load_cached_step(s32);extern void blc_entry_attach(s32,s32,void*,s32);
extern u8 D_08958B20[],D_08972968[];
static inline s32 clamp_inner(u8 a){if(a<9)return a;return 0;}
static inline s32 clamp_kind(u8 a){return clamp_inner(a);}
s32 blc_load_character_step(u8 a,u16 b,u8 c){s32 n=clamp_kind(a);if(blc_load_cached_step(n)){blc_entry_attach(n,b,D_08958B20+((s32)a<<5),c);D_08972968[b+4]=a;return 1;}return 0;}
extern void sprite_set_pos_color(s16,s16,s32,s32),sprite_draw_horizontal_strip(s32,s32),sprite_set_pos_alpha_rgb(s32,s32,s32,s32,u32);
void sprite_draw_horizontal_strip_at(u16 a,u16 b,u16 c,u16 d,s32 e,s32 f){sprite_set_pos_color((s16)b,(s16)c,e,f);sprite_draw_horizontal_strip(a,d);}
extern u8 D_00808080,D_00FFFFFF;
void sprite_draw_strip_zero_tinted_u16(u16 a,u16 b,u16 c,s32 d,s32 e,u8 f){s16 x=a;s16 y=b;void *color=&D_00808080;if(f==1)color=&D_00FFFFFF;sprite_set_pos_alpha_rgb(x,y,d,e,(u32)color);sprite_draw_horizontal_strip(0,c&65535);}