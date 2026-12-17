typedef struct {u8 pad[9]; u8 bank; u16 p; u16 a,b; u8 pad10[8]; u32 value; u8 pad1c[22]; u16 active; s32 time;} Rec;
extern u8 D_0896AC30[];
extern s32 libc_abs_s32(s32);
extern void scenario_advance_wave_phase(void);
extern void slot_draw_wave_layer(s32,u8,u32,s16,s16);
extern void slot_draw_image_layer(s32,u8,u32,s16,s16);
void slot_draw_transition_to_wave(u8 n,s16 x,s16 y){
 Rec *p=(Rec*)((n<<7)+D_0896AC30); u8 b=p->bank, other=b^1;
s32 t=libc_abs_s32(p->time); s32 v=p->value; s32 alpha;
alpha=v!=255?v:((u32)(t*255))>>8;
scenario_advance_wave_phase(); p->active=1;
if(p->a==65535){if(t!=256)slot_draw_wave_layer(n,b,alpha,x,y);}
else if(p->b!=65535){
if(t==256){if(p->a!=65535){u32 v=p->value;if(p->a==p->b)slot_draw_wave_layer(n,b,v,x,y);else slot_draw_image_layer(n,b,v,x,y);}}
else if(p->time>=0){u32 v=p->value;if(p->a==p->b)slot_draw_wave_layer(n,b,v,x,y);else slot_draw_image_layer(n,b,v,x,y);}
else{slot_draw_image_layer(n,other,p->value,x,y);slot_draw_wave_layer(n,b,alpha,x,y);}
}}