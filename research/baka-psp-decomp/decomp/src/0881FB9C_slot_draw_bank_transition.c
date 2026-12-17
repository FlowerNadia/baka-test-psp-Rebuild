typedef struct {u8 p0[9];u8 side;u8 pA[2];u16 first,second;u8 p10[8];u32 alpha;u8 p1C[18];u8 flag2E;u8 p2F[3];u16 active;s32 handle;u8 p38[22];u8 flag4E,flag4F;u8 p50[48];} Layer;
typedef struct {Layer layer[7];u8 p380[42];u16 mode;u8 p3AC[6];u8 special,override;} Layers;
extern Layers D_0896AC30;
extern s32 libc_abs_s32(s32);
extern void slot_draw(s32,s16,s16,s8,s16,s32);
extern void slot_draw_image_layer(s32,u8,u32,s32,s16);
extern void slot1_queue_deferred_draw(s32,u8,u32,s8,s32,s16);
static inline s16 coord9(s32 v){return v;}
void slot_draw_bank_transition(u8 id,s16 x,s16 y,s8 direction,s16 width,u8 option){
 Layer *p=(Layer*)(id<<7);Layers *all=&D_0896AC30;p=(Layer*)((u32)p+(u32)all);u8 side,other;s32 scale;u32 alpha,alpha2,a;s16 delta;s32 end,base;
 s32 one=1;u32 mask=65535;
 p->active=one;
 if(p->second==mask||p->first==mask){slot_draw(id,x,y,direction,width,option);return;}
 side=p->side;other=side^1;
 scale=libc_abs_s32(p->handle);
 delta=direction*((u32)(width*scale)>>8);
 if(scale==256){
 if(p->first!=mask){
 if(id!=1||(id==1&&all->mode==0)){slot_draw_image_layer(id,side,p->alpha,x,y);p->flag4F=one;}
 else if(id==1&&all->mode==1){all->override=one;slot1_queue_deferred_draw(id,side,255,direction,x,y);all->override=0;}
 }
 }else{
 p->flag4F=0;
 if(p->handle>=0){slot_draw_image_layer(id,side,p->alpha,x,y);}
 else {
 u32 fullAlpha=255;long negOne=1; base=x+delta;end=(s16)(base-direction*width);
 if(p->alpha!=fullAlpha)alpha=p->alpha;else alpha=(u32)(scale*255)>>8;alpha2=alpha;
 if(id==negOne&&all->special){
 slot_draw_image_layer(id,other,255,option?coord9(base):coord9(x),y);
 all->override=one;alpha=option?255:alpha;
 {u8 sd=side;s32 e=end;s8 d=direction;slot1_queue_deferred_draw(id,sd,alpha,d,e,y);}all->override=0;
 }else{
 a=255;if(!option){a=255;if(id!=negOne)a=255-alpha;}
 if(id!=negOne&&p->flag4E==negOne&&p->flag2E)a=255;
 slot_draw_image_layer(id,other,a,option?coord9(base):coord9(x),y);
 if(id==negOne){if(!direction)alpha2=alpha;else alpha2=255;}
 else if(!direction){if(p->flag4E==0&&p->flag2E)alpha2=255;}else alpha2=255;
 slot_draw_image_layer(id,side,alpha2,end,y);
 }
 }
 }
 all->override=0;
}