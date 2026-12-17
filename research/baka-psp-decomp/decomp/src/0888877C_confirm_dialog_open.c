typedef struct {s32 type;s16 x,y;u16 w,h;s32 value,flag;u8 pad[72];} Rec8;
typedef struct {u8 p[0x58];s16 alpha,height;u8 p5c,type,id,mode;u8 p60[12];s32 arg3,arg2;u8 p74[4];} State8;
typedef struct {void*p;void(*draw)(s32,s16,s16,u16,u16,s32,s32,s32,s32,s32);} F8;
extern Rec8 system_menu_layouts[];extern State8 system_menu_work;extern F8 window_api;extern u8 D_08AD9F48[];
typedef struct {u8 p[12];u16 mode;} G8;extern G8 game_runtime_flags;
void dialog_bar_reset_counter(s32);void*resource_get_slice_ptr(s32);s32 sceKernelDcacheWritebackRange(void*,s32);
void memset(void*,s32,s32);s32 system_menu_find_action(s32,s32);
void input_map_clear(void*);void input_map_bind(void*,s32,s32,void(*)(void));
void system_menu_confirm_selection(void);void system_menu_cancel(void);void system_menu_cursor_up(void);void system_menu_cursor_down(void);
void confirm_dialog_open(s32 a,s32 b,s32 arg2,s32 arg3){
s32 id=a&255,mode=b&255,v,type,one;Rec8*r=&system_menu_layouts[id];
window_api.draw(r->type&255,r->x,r->y,r->w,r->h,65535,r->value,0,r->flag&255,arg2);
dialog_bar_reset_counter(0);
sceKernelDcacheWritebackRange(resource_get_slice_ptr(0),65536);
sceKernelDcacheWritebackRange(resource_get_slice_ptr(21),64);
memset(&system_menu_work,0,120);
type=r->type;system_menu_work.mode=mode;system_menu_work.type=type;system_menu_work.id=id;system_menu_work.arg3=arg3;system_menu_work.arg2=arg2;
if(system_menu_work.mode==2){system_menu_work.alpha=255;system_menu_work.height=system_menu_work.alpha*152/255;}
memset(D_08AD9F48,0,8);
if(id<2 && game_runtime_flags.mode==2){
v=system_menu_find_action(id,0);one=1;if(v!=255 && v<8)D_08AD9F48[v]=one;
v=system_menu_find_action(id,1);if(v!=255 && v<8)D_08AD9F48[v]=one;
}
input_map_clear(&system_menu_work);
input_map_bind(&system_menu_work,8192,0,system_menu_confirm_selection);
input_map_bind(&system_menu_work,16384,0,system_menu_cancel);
input_map_bind(&system_menu_work,16,1,system_menu_cursor_up);
input_map_bind(&system_menu_work,64,1,system_menu_cursor_down);
}