extern void media_playback_init_ex(s32,s32,s32,s32,s32,s32,s32);
void media_playback_init(s32 a,s32 b,s32 c,s32 d){media_playback_init_ex(a&0xffff,b,c&255,d&255,2,65535,0);}
typedef struct {u8 data[56];u8 enabled;u8 pad[3];} Record60;
extern Record60 media_entry_table[5];
u8 media_entry_is_enabled(u16 index){if(index<5){if(media_entry_table[index].enabled==1)return 1;}return 0;}
typedef struct {s32 a,b,c,d,e,pad;u16 f,g,h,i;} Record32;
extern Record32 ui_digit_styles[64];
void ui_digit_style_set(u8 index,s32 a,s32 b,s32 c,s32 d,s32 e,u16 f,u16 g,u16 h,u16 i){Record32*p;if(index<64){p=&ui_digit_styles[index];p->a=a;p->b=b;p->c=c;p->d=d;p->e=e;p->f=f;p->g=g;p->h=h;p->i=i;}}
extern f32 choice_wave_amplitude;
typedef struct {s16 value;s16 pad[5];} Entry12;
typedef struct {u8 pad,count;u8 rest[6];Entry12 entries[1];} Menu;
s32 choice_wave_get_relative_y(Menu*p,s32 index){index &=255;if(index<p->count){index=(s16)(p->entries[index].value-(s32)(choice_wave_amplitude+choice_wave_amplitude));return index;}return 0;}