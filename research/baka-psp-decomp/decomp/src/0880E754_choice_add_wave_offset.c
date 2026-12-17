typedef struct{ s16 value;u8 pad[10];} Entry;
typedef struct{u8 pad[0x120];Entry entries[16];} Data;
extern Data dialogue_script_state;
void choice_subtract_wave_offset_arg3(s32 a,s32 unused,s16*p){*p-=dialogue_script_state.entries[a&255].value;}
void choice_subtract_wave_offset(s32 a,s16*p){*p-=dialogue_script_state.entries[a&255].value;}
void choice_add_wave_offset(s32 a,s16*p){*p+=dialogue_script_state.entries[a&255].value;}
typedef struct{u8 pad[0x30];s16 a,b;u8 pad34[3];u8 c;s16 x,y;} Draw;
extern Draw dialogue_tile_draw_params;
extern u8 dialogue_tile_sizes[];
extern void dialogue_bind_texture_slot(s32),draw_textured_tile(void*,void*,s32,s32);
void choice_draw_text_row(s32 a,s16 b,s16 c,s32 d){Draw*p=&dialogue_tile_draw_params;s32 t=a&255;p->a=0;p->b=t*18;p->c=d&65535;p->x=b+28;p->y=c+11;dialogue_bind_texture_slot(9);draw_textured_tile((u8*)p+0x30,dialogue_tile_sizes+0x18,0,0);}