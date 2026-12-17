typedef union {struct {u8 pad[9];u8 type;u8 p0[2];u16 v;u8 p1[10];u32 a;u8 p2[22];u16 z;s32 t;u8 p3[23];u8 flag;u8 p4[48];};u16 half[64];s32 words[32];} ObjC;
extern u8 D_0896AC30[];
extern s32 libc_abs_s32(s32);
extern void slot_draw_image_layer(s32,u8,u32,s32,s16);
void slot_draw(u8 id,s16 x,s16 y,s8 dir,s16 width,u8 mode){
ObjC *p=(ObjC*)((id<<7)+D_0896AC30);u8 type;u32 t;u16 v;s32 alpha;u32 a;s16 delta;s32 xx;
p->half[25]=0;type=p->type;t=libc_abs_s32(p->words[13]);
if(t==256){if(p->v!=65535){slot_draw_image_layer(id,type,p->a,x,y);p->flag=1;}goto done;}
else{
a=p->a;p->flag=0;
if(a!=255)alpha=a;else alpha=(u32)(t*255)>>8;
if(mode==1)alpha=a;
if(p->v==65535){if(p->t<0){slot_draw_image_layer(id,type,alpha,(s16)(x+(s16)(dir*((u32)(width*t)>>8))-dir*width),y);goto done;}return;}
else{delta=(s16)(dir*((u32)(width*(256-t))>>8));x=(s16)(mode ? x+delta : x);slot_draw_image_layer(id,type,alpha,x,y);}
}
done:D_0896AC30[0x3b3]=0;
}