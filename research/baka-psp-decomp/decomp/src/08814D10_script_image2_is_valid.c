typedef struct {u8 pad0[4];u16 *script;u8 pad8[4];u8 flagC,padD,flagE;u8 padF[0x1ec-15];u8 a,pad1ed;u16 b;u8 c,d,e,f;u16 g;u8 rest[0x43c-0x1f6];u8 clear[0x5c];} State;
extern State dialogue_script_state;
typedef struct {u8 pad[0x90];s32 value;} Table;
extern Table sprite_resource_table;
extern void (*scene_api[])(void);
extern void *memset(void*,s32,u32);
extern s32 texture_upload_resident_slices_step(s32,s32);
extern void texture_upload_resident_palette(s32,s32),asset_reset_load_steps(void),script_image2_reset(void);
#define F(o,t) (*(t*)(dialogue_script_state+(o)))
void script_image2_clear_area(void){memset(dialogue_script_state.clear,0,0x5c);}
s32 script_image2_upload_step(void){if(texture_upload_resident_slices_step(7,sprite_resource_table.value)){texture_upload_resident_palette(25,sprite_resource_table.value);asset_reset_load_steps();script_image2_clear_area();scene_api[9]();return 1;}return 0;}
s32 script_image2_is_valid(void){s32 a=dialogue_script_state.a;if(a!=0 && dialogue_script_state.b<1 && a<129 && dialogue_script_state.d<61)return 1;script_image2_reset();return 0;}
void script_op_image2_load(void){u16 *p;dialogue_script_state.flagC=0;dialogue_script_state.flagE=0;script_image2_reset();p=dialogue_script_state.script;dialogue_script_state.a=p[2];dialogue_script_state.c=0;dialogue_script_state.b=p[1];dialogue_script_state.d=p[3];dialogue_script_state.e=1;dialogue_script_state.f=0;dialogue_script_state.g=0;if(!script_image2_is_valid())script_image2_reset();dialogue_script_state.script+=4;}