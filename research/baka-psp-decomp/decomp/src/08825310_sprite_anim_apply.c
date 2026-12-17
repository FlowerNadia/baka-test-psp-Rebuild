typedef struct {s32 z,w,h;} Size;
typedef struct {u32 z,word;} Cmd;
typedef struct {u16 a,kind;u8 rest[24];} Meta;
typedef struct {u16 id;u8 rest[26];} State;
typedef struct {u32 a,b,c,count;} Group;
extern Meta sprite_anim_presets[];
extern State sprite_anim_slots[];
extern void (*sprite_anim_callbacks[])(void*,s32);
extern Group sprite_resource_table[];
extern s32 sprite_active_resource;
extern s32 ui_counter_step_wrap_or_bounce(void*);
void sprite_anim_offset_rgb(Size*a,Cmd*b){u32 x=b->word;b->word=(x&0xFF000000)|(((x&0xFFFFFF)+a->h*a->w)&0xFFFFFF);}
void sprite_anim_apply(s32 a,s32 b){a&=255;sprite_anim_callbacks[sprite_anim_presets[a].kind](&sprite_anim_slots[a],b);}
s32 sprite_anim_step_counter(s32 a){a&=255;if(a<20)return ui_counter_step_wrap_or_bounce((u8*)sprite_anim_slots+a*28+8);return 1;}
void sprite_anim_set_sprite(s32 a,s32 b){u16 n=b;s32 i=a&255;if(n<sprite_resource_table[sprite_active_resource].count&&i<20)sprite_anim_slots[i].id=n;}
