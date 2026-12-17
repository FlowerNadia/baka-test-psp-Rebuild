typedef struct {u32 id;s16 x,y;u16 w,h;u32 value,flags;u16 pad14,code;u8 pad18[16];} ImageInfo;
typedef struct {u8 pad[0x5d];u8 id,index,type,active;u8 pad61[2];u8 code;u8 pad64[2];u8 enabled,mode;u16 width;s16 y;s32 flags,arg,tail;} DisplayState;
extern ImageInfo sprite_dialog_descriptors[];
extern DisplayState sprite_dialog_state;
typedef void (*Draw)(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern Draw window_api[];
typedef void (*Event)(void*);
extern void sprite_dialog_confirm(void*),sprite_dialog_cancel(void*),sprite_dialog_toggle_choice(void*);
extern void *resource_get_slice_ptr(s32);
extern void sceKernelDcacheWritebackRange(void*,s32),memset(void*,s32,s32),dialog_bar_reset_counter(s32),input_map_clear(void*),input_map_bind(void*,s32,s32,Event);
void sprite_dialog_open(s32 a,s32 b,s32 c,s32 d){
s32 index=a&255,type=b&255,mode=c&255;
if(index<50){
ImageInfo *r; s16 x; s32 y,w;
sceKernelDcacheWritebackRange(resource_get_slice_ptr(0),65536);
sceKernelDcacheWritebackRange(resource_get_slice_ptr(21),64);
memset(&sprite_dialog_state,0,120);
r=&sprite_dialog_descriptors[index];
#define PREP sprite_dialog_state.width=0;sprite_dialog_state.enabled=
#define ARGS sprite_dialog_state.mode=mode;sprite_dialog_state.y=0;{s32 width=sprite_dialog_state.width;mode=r->id&255;x=r->x-width/2;{s32 rw=r->w;y=r->y;w=rw+width;}}
if(mode==255){PREP 0;ARGS}else{PREP 1;ARGS}
window_api[1](mode,x,y,w,r->h,65535,r->value,0,r->flags&255,d);
dialog_bar_reset_counter(1);
sprite_dialog_state.id=r->id;sprite_dialog_state.index=index;
{s32 code=r->code;sprite_dialog_state.type=type;sprite_dialog_state.active=1;sprite_dialog_state.code=code;}
sprite_dialog_state.flags=0x4000;sprite_dialog_state.arg=d;
input_map_clear(&sprite_dialog_state);
input_map_bind(&sprite_dialog_state,0x2000,0,sprite_dialog_confirm);
input_map_bind(&sprite_dialog_state,0x4000,0,sprite_dialog_cancel);
input_map_bind(&sprite_dialog_state,0x80,0,sprite_dialog_toggle_choice);
input_map_bind(&sprite_dialog_state,0x20,0,sprite_dialog_toggle_choice);
}
#undef PREP
#undef ARGS
}