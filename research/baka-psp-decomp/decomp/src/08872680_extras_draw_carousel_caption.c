typedef struct {u8 pad[0x5dd];u8 current,previous;u8 gap[0x28];u8 active;u8 gap608[4];s8 direction;u8 timer;} State6;
extern State6 extras_menu_state;
extern s16 extras_carousel_caption_x[];
extern u8 D_00FFFFFF[];
extern struct {u8 pad[12];f32 (*out)(u8);f32 (*in)(u8);} D_0893C00C;
extern void sprite_draw_id_at(u16,s16,s16,s32,s32);
void extras_draw_carousel_caption(u32 color){
 State6 *p=&extras_menu_state;s32 a,b,rgb,t,shade,sign,divisor,small;u8 alpha;s32 x;s16 dx;
 if(p->active){
 {u32 high=color&0xff000000;alpha=high>>24;b=0;a=0;t=p->timer;small=t<8;divisor=255;rgb=color&(u32)D_00FFFFFF;}
 a=0;if(small)a=((8-t)*255/8)&255;
 b=0;if(t>=9)b=((t*255-2040)/8)&255;
 shade=((alpha*a/divisor)<<24)|rgb;
 dx=(s16)(s32)(D_0893C00C.out(((t<<6)/16)&255)*120.0f);
 sign=1;if(p->direction>0)sign=-1;
 dx=dx*sign;{s32 id=p->previous+1;x=extras_carousel_caption_x[p->previous]+dx;sprite_draw_id_at(id,x,228,65535,shade);}
 shade=((alpha*b/divisor)<<24)|rgb;
 {s16 dx2;s32 sign2;dx2=(s16)(s32)(D_0893C00C.in(((p->timer<<6)/16)&255)*120.0f);
 sign2=-1;if(p->direction>0)sign2=1;
 dx2=dx2*sign2;
 sprite_draw_id_at(p->current+1,extras_carousel_caption_x[p->current]+dx2,228,65535,shade);}
 }else sprite_draw_id_at(p->current+1,extras_carousel_caption_x[p->current],228,65535,color);
}