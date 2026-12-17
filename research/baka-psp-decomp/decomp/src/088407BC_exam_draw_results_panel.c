typedef struct {u8 pad0[9];u8 pulse;u8 padA[2];s16 pulseAlpha;u8 padE[10];f32 angle,pulseScale,scale,rotation;u32 amount,numA,numB;u8 pad34,show;s16 alpha;u8 showA,showB,showAmount;} Panel;
typedef struct {u8 pad[0x370];u8 *res;} Resources;
extern Resources sprite_resource_table;extern u8 D_0893C660[],D_004D4D4D[],D_00FFFFFF[],D_00FC00A6[],D_014C00A6[],D_00FC00F4[],D_014C00F4[];
void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_nine_slice(s32,s32,s32,s16,s16,s32);void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);
void sprite_draw_id_at(s32,s16,s16,s32,s32);void ui_draw_three_digits_at(s32,u32,s16,s16,s32,s32);void ui_draw_two_digits_at(s32,u32,s16,s16,s32,s32);
void ui_draw_digit_symbol_at(s32,u32,s16,s16,s32);void ui_draw_decimal_at(s32,u32,s16,s16,s32,s32,s32);
void solid_rect_begin(s32,s32);void solid_rect_draw_xywh(s16,s16,s32,s32,s32);
void sprite_draw_centered_scale(s32,s32,s32,s32,s32,f32);
void libc_copy_bytes(void*,void*,s32);void quad_draw_z_rotated_scaled(void*,void*,void*,s32,f32,f32);
static __inline void init_center(f32 *v,f32 x,f32 y,f32 z,f32 w){v[0]=x;v[1]=y;v[2]=z;v[3]=w;}
void exam_draw_results_panel(Panel*p,s16 x,s16 y,u32 color){
f32 center[4];u8 quad[64];u32 verts[4][4];Resources *res; s16 xx,ya,yb,yc;u32 n,rgb,c,alpha,divisor,limit; s32 raw,yraw;u8 flag;f32 theta;
sprite_set_active_resource(55);res=&sprite_resource_table;texture_bind_with_offsets(res->res+12,0,0);
sprite_draw_nine_slice(135,172,114,x,y,color);sprite_draw_horizontal_strip_at(132,(u16)(x+18),(u16)(y+18),152,65535,color);
sprite_draw_id_at(144,(s16)(x+68),(s16)(y+20),65535,color);
xx=x+28;ya=y+44;sprite_draw_id_at(128,xx,ya,65535,color);
yb=y+68;sprite_draw_id_at(129,xx,yb,65535,color);yraw=y+96;flag=p->showA;yc=yraw;
if(flag){n=p->numA;limit=10000;divisor=100;raw=x+136;xx=raw;if(n==limit)ui_draw_three_digits_at(24,n/divisor,(s16)(x+88),ya,color,3);else ui_draw_two_digits_at(24,n/divisor,(s16)(x+100),ya,color,1);ui_draw_digit_symbol_at(24,p->numA/10%10,xx,ya,color);}
if(p->showB){n=p->numB;limit=10000;divisor=100;raw=x+136;xx=raw;if(n==limit)ui_draw_three_digits_at(24,n/divisor,(s16)(x+88),yb,color,3);else ui_draw_two_digits_at(24,n/divisor,(s16)(x+100),yb,color,1);ui_draw_digit_symbol_at(24,p->numB/10%10,xx,yb,color);}
if(p->showAmount)ui_draw_decimal_at(25,p->amount,(s16)(x+58),yc,color,1,5);
xx=x+154;sprite_draw_id_at(148,xx,ya,65535,color);sprite_draw_id_at(148,xx,yb,65535,color);
xx=x+128;sprite_draw_id_at(127,xx,ya,65535,color);sprite_draw_id_at(127,xx,yb,65535,color);sprite_draw_id_at(149,(s16)(x+148),yc,65535,color);
solid_rect_begin(((color&0xff000000)>>24<<24)|(u32)D_004D4D4D,65535);
xx=x+26;solid_rect_draw_xywh(xx,(s16)(y+62),144,1,0);solid_rect_draw_xywh(xx,(s16)(y+86),144,1,0);solid_rect_draw_xywh((s16)(x+56),(s16)(y+121),114,1,0);
if(p->show){
sprite_set_active_resource(55);texture_bind_with_offsets(res->res+12,1,1);
alpha=p->alpha<<24;rgb=color&(u32)D_00FFFFFF;n=p->amount;color=alpha|rgb;
if(n>=8000){sprite_draw_centered_scale(104,305,190,65535,color,p->scale);if(p->pulse)sprite_draw_centered_scale(104,305,190,65535,(p->pulseAlpha<<24)|rgb,p->pulseScale);}
else if(n>=6000)sprite_draw_centered_scale(105,311,192,65535,color,p->scale);
else if(p->rotation==0.0f)sprite_draw_centered_scale(106,311,192,65535,color,p->scale);
else{
theta=p->angle*8.0f;{s16 offset=(s32)theta;init_center(center,0.0f,232.0f,0.0f,0.0f);center[0]=(f32)offset+350.0f;}
libc_copy_bytes(quad,D_0893C660,64);
verts[0][0]=(u32)D_00FC00A6;verts[1][0]=(u32)D_014C00A6;verts[2][0]=(u32)D_00FC00F4;verts[3][0]=(u32)D_014C00F4;
verts[3][1]=color;verts[2][1]=color;verts[1][1]=color;verts[0][1]=color;
quad_draw_z_rotated_scaled(verts,quad,center,0,theta*3.1415927f/180.0f,1.0f);
}
}
}