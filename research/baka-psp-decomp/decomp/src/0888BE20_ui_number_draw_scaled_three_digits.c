typedef struct {u32 texture,pad;s16 x,y;} Draw7;
typedef struct {u32 a,b,advance;u8 pad[12];u32 params;u16 w,h;} Font7;
extern Font7 ui_digit_styles[64];
extern u32 ui_digit_tile_uv(u8,u16);
extern void ui_split_tens_ones(u32,u16*,u16*),draw_textured_tile(void*,void*,s32,s32);
void ui_number_draw_scaled_three_digits(u8 font,u32 number,Draw7 *obj,u8 mode,u16 ox,u16 oy,f32 scale){
u16 digits[2];u16 oldh,oldw,oldy,oldx;
Font7 *p=&ui_digit_styles[font];u16 hundreds;s16 advance;s32 visible; s32 three,two;
s16 dx,dy,cx,cy;
if(font<64 && number<1000){
 hundreds=number/100;number-=hundreds*100;
 oldx=obj->x;oldy=obj->y;oldw=p->w;oldh=p->h;
 dx=(ox-(obj->x+(p->w>>1)))*scale;
 dy=(oy-(obj->y+(p->h>>1)))*scale;
 p->w=p->w*scale;
 p->h=p->h*scale;
 cx=dx+(p->w>>1);
 cy=dy+(p->h>>1);
 obj->x=ox-cx;
 obj->y=oy-cy;
 three=3;
 {s32 a=p->advance;f32 fa=(f32)a;visible=mode|hundreds;if(a<0)fa+=4294967296.0f;advance=(s16)(s32)(fa*scale);}
 if(mode==three||hundreds){obj->texture=ui_digit_tile_uv(font,hundreds);draw_textured_tile(obj,&p->params,0,0);}
 else if(mode==2)obj->x-=advance>>1;
 if(visible)obj->x+=advance;
 ui_split_tens_ones(number,&digits[0],&digits[1]);
 if(mode==three||hundreds||(two=2,digits[0])){obj->texture=ui_digit_tile_uv(font,digits[0]);draw_textured_tile(obj,&p->params,0,0);visible|=digits[0];}
 else{switch(mode){case 2:visible|=digits[0];obj->x-=advance>>1;break;default:visible|=digits[0];break;}}
 if(visible)obj->x+=advance;
 obj->texture=ui_digit_tile_uv(font,digits[1]);draw_textured_tile(obj,&p->params,0,0);
 obj->x=oldx;obj->y=oldy;p->w=oldw;p->h=oldh;
}
}