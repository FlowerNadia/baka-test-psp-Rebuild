typedef struct{u8 pad[8];u32 *commands;} GuState;extern s32 D_08AE9C88;
static inline void emiti(s32 cmd,u32 value){u32*p=((GuState*)D_08AE9C88)->commands;*p++=((u32)cmd<<24)|value;((GuState*)D_08AE9C88)->commands=p;}
void gu_set_ambient_light(u32 a){emiti(0x5c,(a<<8)>>8);emiti(0x5d,a>>24);}
void gu_set_ambient_material(u32 a){emiti(0x55,(a<<8)>>8);emiti(0x58,a>>24);}
void gu_set_material_colors(s32,s32,s32,s32,s32);
void gu_set_light_type_position(s32,s32,s32,s32,s32);
void gu_set_model_colors(s32 a,s32 b,s32 c,s32 d){gu_set_material_colors(D_08AE9C88,a,b,c,d);}
void gu_set_light(s32 a,s32 b,s32 c,s32 d){gu_set_light_type_position(D_08AE9C88,a,b,c,d);}