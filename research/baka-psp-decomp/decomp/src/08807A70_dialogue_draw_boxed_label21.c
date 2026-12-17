typedef struct{u8 pad[0x2BD];u8 enabled,visible,pad2;s16 x;u16 alpha;} UiState;
extern UiState dialogue_script_state;
typedef struct {void(*fn[26])(s32,u32,s32);} UiApi;
extern UiApi window_api;
extern u8 dialogue_texture_slots[],dialogue_tile_sizes[],D_00FFFFFF[];
typedef struct {u8 pad[0x50];s32 flags;u8 p54[3],alpha;s16 x;} UiDraw;
extern UiDraw dialogue_tile_draw_params;
extern void texture_bind_with_offsets(void*,s32,s32),draw_textured_tile(void*,void*,s32,s32);
void dialogue_draw_boxed_label21(void){s16 x;u16 a;if(dialogue_script_state.enabled&&dialogue_script_state.visible){a=dialogue_script_state.alpha;x=dialogue_script_state.x+10;window_api.fn[5](4,(a<<24)|(u32)D_00FFFFFF,9);texture_bind_with_offsets(dialogue_texture_slots+12,1,1);dialogue_tile_draw_params.flags=0x6C0000;dialogue_tile_draw_params.alpha=a;dialogue_tile_draw_params.x=x;draw_textured_tile(&dialogue_tile_draw_params.flags,dialogue_tile_sizes+0x28,0,0);}}