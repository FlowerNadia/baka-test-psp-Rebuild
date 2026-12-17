/* identical to ui_draw_two_digits_at (matched), with its names changed by decompdecomp */
typedef struct{u32 a,color;s16 x,y;u32 z;} Draw;
extern Draw ui_digit_draw_state;
extern void ui_number_draw_three_digits(u8,s32,Draw*,u8);
extern void ui_digit_draw_tile(u8,s32,Draw*);
extern void ui_number_draw_u32_columns(u8,s32,Draw*,u8,u8);
void ui_draw_three_digits_at(u8 a,s32 b,s16 x,s16 y,u32 c,u8 d){if(c&0xff000000){ui_digit_draw_state.color=c;ui_digit_draw_state.x=x;ui_digit_draw_state.y=y;ui_number_draw_three_digits(a,b,&ui_digit_draw_state,d);}}
void ui_draw_digit_symbol_at(u8 a,s32 b,s16 x,s16 y,u32 c){if(c&0xff000000){ui_digit_draw_state.color=c;ui_digit_draw_state.x=x;ui_digit_draw_state.y=y;ui_digit_draw_tile(a,b,&ui_digit_draw_state);}}
void ui_draw_decimal_at(u8 a,s32 b,s16 x,s16 y,u32 c,u8 d,u8 e){if(c&0xff000000){ui_digit_draw_state.color=c;ui_digit_draw_state.x=x;ui_digit_draw_state.y=y;ui_number_draw_u32_columns(a,b,&ui_digit_draw_state,d,e);}}
typedef struct{u32 v[4];s8 a;u8 b;u16 c;} Preset;
extern Preset anim_counter_presets[];
extern void libc_copy_bytes(void*,const void*,u32);
extern void memset(void*,s32,u32);
void anim_counter_load_preset(Preset*p,u8 i,u8 all){if(i<17){Preset*q=&anim_counter_presets[i];if(all){libc_copy_bytes(p,q,20);return;}p->v[0]=q->v[0];p->a=q->a;p->b=q->b;return;}memset(p,0,20);}
