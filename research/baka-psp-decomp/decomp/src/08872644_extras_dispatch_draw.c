typedef struct {s32 v[16];} Matrix;
extern Matrix *gum_current_matrix;
void gum_store_matrix(Matrix*d){*d=*gum_current_matrix;}
extern u8 extras_menu_state[];
typedef struct {void (*f[8])(void);} Dispatch;
extern Dispatch extras_menu_callbacks[];
extern struct {void *pad[18];s32 (*step)(void*,s32,s32);} D_0893C00C;
void extras_dispatch_draw(void){extras_menu_callbacks[extras_menu_state[0x5d9]].f[3]();}
void extras_get_menu_colors(u8 n,s32*a,s32*b,s32*c){u8*p=extras_menu_state+n*0x154;*a=(*(s16*)(p+0x16)<<24)|0xffffff;*b=((*(s16*)(p+0x16)*255/255)<<24)|0x989898;*c=((*(s32*)p**(s16*)(p+0x14)/255)<<24)|0xffffff;}
s32 extras_fade_in_selected_menu_tick(void){if(D_0893C00C.step(extras_menu_state+extras_menu_state[0x5dd]*0x154+0x16,32,255)&&D_0893C00C.step(extras_menu_state+extras_menu_state[0x5dd]*0x154+0x14,32,255))return 1;return 0;}