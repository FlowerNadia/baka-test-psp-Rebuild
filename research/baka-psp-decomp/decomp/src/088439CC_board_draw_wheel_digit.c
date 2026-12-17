typedef struct {u32 uv,color,pad[2];} Vertex;
extern void memset(void*,s32,u32);
extern void quad_draw_y_rotated_scaled(Vertex*,void*,f32*,s32,f32,f32);
extern char D_0893C980[];
static inline void clearPos(f32*p){p[0]=0.f;p[1]=0.f;p[2]=0.f;p[3]=0.f;}
void board_draw_wheel_digit(s16 x,s16 y,u8 index,u32 color,f32 sx,f32 sy){f32 pos[4];Vertex v[4];s32 off;clearPos(pos);pos[0]=(f32)x;pos[1]=(f32)y;off=index*36;memset(v,0,64);v[3].color=color;v[2].color=color;v[1].color=color;v[0].color=color;v[0].uv=off;v[1].uv=off|0x240000;v[2].uv=off+36;v[3].uv=(off+36)|0x240000;quad_draw_y_rotated_scaled(v,D_0893C980,pos,0,sx,sy);}