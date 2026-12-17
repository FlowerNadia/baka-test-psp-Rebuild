typedef struct {s32 v[16];} Matrix;
extern Matrix *gum_current_matrix;
void gum_store_matrix(Matrix*d){*d=*gum_current_matrix;}
typedef struct {s32 value;u8 pad[16];s16 alpha,fade;u8 rest[0x13c];} Rec;
extern u8 extras_menu_state[]; extern u8 D_00FFFFFF[],D_00989898[];
typedef struct {void (*f[8])(void);} Dispatch;
extern Dispatch extras_menu_callbacks[];
extern struct {void *pad[18];s32 (*step)(void*,s32,s32);} D_0893C00C;
void extras_dispatch_draw(void){extras_menu_callbacks[extras_menu_state[0x5d9]].f[3]();}
void extras_get_menu_colors(u8 n,s32*a,s32*b,s32*c){Rec*p=(Rec*)(n*0x154+extras_menu_state);*a=(p->fade<<24)|(s32)D_00FFFFFF;*b=((p->fade*255/255)<<24)|(s32)D_00989898;*c=((p->value*p->alpha/255)<<24)|(s32)D_00FFFFFF;}
s32 extras_fade_in_selected_menu_tick(void){if(D_0893C00C.step(extras_menu_state+extras_menu_state[0x5dd]*0x154+0x16,32,255)){if(D_0893C00C.step(extras_menu_state+extras_menu_state[0x5dd]*0x154+0x14,32,255))return 1;}return 0;}