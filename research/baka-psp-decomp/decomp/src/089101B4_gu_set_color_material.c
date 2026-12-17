typedef struct {u32 x,y;u32*commands;} GU;extern GU*D_08AE9C88;
void gu_set_color_material(s32 a){*D_08AE9C88->commands++=(0x53<<24)|(a&7);}
