extern u8 dialogue_script_state[],sprite_resource_table[];
extern void (*scene_api[])(void);
extern void *memset(void*,s32,u32);
extern s32 texture_upload_resident_slices_step(s32,s32);
extern void texture_upload_resident_palette(s32,s32),asset_reset_load_steps(void),script_image2_reset(void);
#define F(o,t) (*(t*)(dialogue_script_state+(o)))
void script_image2_clear_area(void){memset(dialogue_script_state+0x43c,0,0x5c);}
s32 script_image2_upload_step(void){if(texture_upload_resident_slices_step(7,*(s32*)(sprite_resource_table+0x90))){texture_upload_resident_palette(25,*(s32*)(sprite_resource_table+0x90));asset_reset_load_steps();script_image2_clear_area();scene_api[9]();return 1;}return 0;}
s32 script_image2_is_valid(void){s32 a=F(0x1ec,u8);if(a!=0 && F(0x1ee,u16)<1 && a<129 && F(0x1f1,u8)<61)return 1;script_image2_reset();return 0;}
void script_op_image2_load(void){u16 *p;F(0xc,u8)=0;F(0xe,u8)=0;script_image2_reset();p=F(4,u16*);F(0x1ec,u8)=p[2];F(0x1f0,u8)=0;F(0x1ee,u16)=p[1];F(0x1f1,u8)=p[3];F(0x1f2,u8)=1;F(0x1f3,u8)=0;F(0x1f4,u16)=0;if(!script_image2_is_valid())script_image2_reset();F(4,u8*)+=8;}