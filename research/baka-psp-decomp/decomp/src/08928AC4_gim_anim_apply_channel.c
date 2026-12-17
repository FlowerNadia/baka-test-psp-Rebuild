typedef struct {u8 pad[8];u16 width,height;} Texture;
typedef struct {s32 a;u32 flags,b;Texture *tex;u8 pad0[16];f32 u,v,s,t;u8 pad1[20];s32 x,x2,y,y2;u8 pad2[28];s32 fields[7];} Sprite;
extern f32 D_08957070;extern void gim_texture_select_clut_field(Sprite*,s32);
void gim_anim_apply_channel(Sprite *p,u32 which,f32 value){s32 n;Texture *tex=p->tex;
if(value>=0.0f)n=(s32)value;else n=(s32)(value+D_08957070)+0xff800000;
switch(which){
case 16:if(tex){p->flags|=32;p->u=value/(f32)(1<<(32-__builtin_allegrex_clz((u32)tex->width-1)));}break;
case 1:gim_texture_select_clut_field(p,n);break;
case 3:p->x2=n;p->x=n;break;
case 11:p->y2=n;p->y=n;break;
case 17:if(tex){p->flags|=32;p->v=value/(f32)(1<<(32-__builtin_allegrex_clz((u32)tex->height-1)));}break;
case 18:if(tex){p->flags|=32;p->s=value/(f32)(1<<(32-__builtin_allegrex_clz((u32)tex->width-1)));}break;
case 19:if(tex){p->flags|=32;p->t=value/(f32)(1<<(32-__builtin_allegrex_clz((u32)tex->height-1)));}break;
case 32:p->fields[0]=n;break;case 34:p->fields[1]=n;break;case 35:p->fields[2]=n;break;case 36:p->fields[3]=n;break;case 37:p->fields[4]=n;break;case 38:p->fields[5]=n;break;case 39:p->fields[6]=n;break;
}}