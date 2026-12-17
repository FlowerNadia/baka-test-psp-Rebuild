typedef struct {u8 pad[8];u32 *commands;} GuState;
extern GuState *D_08AE9C88;
void gu_context_set_patch_primitive(GuState*,s32);
void gu_set_material_color_masked(GuState*,s32,s32);
static inline void emiti(s32 cmd,u32 value){u32*p=D_08AE9C88->commands;*p++=((u32)cmd<<24)|value;D_08AE9C88->commands=p;}
void gu_set_screen_offset(s32 a,s32 b){emiti(0x4c,a<<4);emiti(0x4d,b<<4);}
void gu_set_patch_primitive(s32 a){gu_context_set_patch_primitive(D_08AE9C88,a);}
void gu_set_ambient_light(u32 a){emiti(0x5c,(a<<8)>>8);emiti(0x5d,a>>24);}
void gu_set_all_material_colors(s32 a){GuState *c=D_08AE9C88;gu_set_material_color_masked(c,7,a);}