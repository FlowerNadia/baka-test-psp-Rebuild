extern u8 D_08958820[];
extern u16 D_089354A8[];
typedef struct {u16 x,y,z,w;} Rect;
extern Rect D_08958960;
extern void slot_action_build_quad(s32,s32,s16,s16);
extern void render_draw_2d_triangle_strip(void*,s32),draw_textured_tile(void*,void*,s32,s32);
void slot_action_draw_1_conditional(void *unused,u8 *p,s16 x,s16 y){slot_action_build_quad(1,0,x,y);if(p[2])render_draw_2d_triangle_strip(D_08958820,4);}
void slot_action_draw_4_conditional(void *unused,u8 *p,s16 x,s16 y){slot_action_build_quad(4,0,x,y);if(p[2])render_draw_2d_triangle_strip(D_08958820,4);}
void slot_action_draw_7_resized(u16 *a,u8 *b,s16 x,s16 y){u16 t;slot_action_build_quad(7,0,(s16)(x+a[4]),y);t=D_089354A8[b[2]];D_08958960.w=t;D_08958960.y=t;draw_textured_tile(D_08958820,&D_08958960,0,0);}
u32 slot_action_fade_color(s32 a,s32 b,s32 scale,u32 color){s32 x=a&255; s32 y=b&255; s32 alpha;if(x>=y){alpha=((color&0xff000000U)>>24)*(255-((scale&65535)*(x-y)))/255U;alpha&=65535;if(alpha>=256)alpha=0;color=(alpha<<24)|(color&0xffffff);}return color;}