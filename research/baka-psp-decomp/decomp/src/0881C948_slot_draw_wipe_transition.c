typedef struct {u8 pad[9];u8 mode,flagA,flagB;u16 a,b;u8 p10[34];u16 state;s32 handle;} State5;
extern u8 D_0896AC30[];
extern s32 libc_abs_s32(s32);
extern void slot_draw_image_layer(s32,u8,u32,s16,s16);
extern void slot1_draw_horizontal_wipe(s32,u8,s32,s16,s16,s8,s32);
extern void slot1_queue_deferred_draw(s32,u8,s32,s8,s16,s16);
void slot_draw_wipe_transition(u8 id,s16 x,s16 y,s8 z){
State5 *p=(State5*)(D_0896AC30+(id<<7));u8 mode=p->mode,other;s32 r;
p->state=2;other=mode^1;r=libc_abs_s32(p->handle);
if(p->b==65535||p->a==65535){
if(r==256&&p->flagA==0){if(p->a!=65535)slot_draw_image_layer(id,mode,255,x,y);}
else if(p->a==65535){if(p->handle>=0){if(p->flagB!=0)goto draw;}else{draw:slot1_draw_horizontal_wipe(id,mode,r,x,y,z,1);}}
else slot1_draw_horizontal_wipe(id,mode,r,x,y,z,1);
}else{
if(r==256&&p->flagA==0){if(p->a!=65535)slot_draw_image_layer(id,mode,255,x,y);}
else if(p->handle>=0&&p->flagB==0){slot_draw_image_layer(id,mode,255,x,y);}
else{if(p->a!=65535)slot_draw_image_layer(id,other,255,x,y);D_0896AC30[0x3b3]=1;slot1_queue_deferred_draw(id,mode,r,z,x,y);D_0896AC30[0x3b3]=0;}
D_0896AC30[0x3b3]=0;
}}