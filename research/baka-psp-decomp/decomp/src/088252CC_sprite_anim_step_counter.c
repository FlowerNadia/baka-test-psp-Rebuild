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
extern u8 D_00FFFFFF;
void sprite_anim_offset_rgb(Size*a,Cmd*b){s32 x=b->word;b->word=(((x&(s32)&D_00FFFFFF)+a->h*a->w)&(s32)&D_00FFFFFF)|(x&0xFF000000);}
void sprite_anim_apply(s32 a,s32 b){a&=255;sprite_anim_callbacks[sprite_anim_presets[a].kind](&sprite_anim_slots[a],b);}
s32 sprite_anim_step_counter(s32 a){s32 r=1;a&=255;if(a<20){u32 base=(u32)((u8*)sprite_anim_slots+8);r=ui_counter_step_wrap_or_bounce((void*)(a*28+base));}return r;}
void sprite_anim_set_sprite(u8 a,u16 b){s32 i;u16 n;n=b;i=a;if(n<*(u32*)((u8*)sprite_resource_table+sprite_active_resource*16+12)&&i<20)*(u16*)(i*28+(u8*)sprite_anim_slots)=n;}
