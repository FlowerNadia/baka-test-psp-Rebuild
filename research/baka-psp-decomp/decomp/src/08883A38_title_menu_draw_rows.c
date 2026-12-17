typedef struct {u8 p0[0x5e];s16 alpha;u8 p60[0x11];u8 selected;s8 direction;u8 moving;u8 p74[2];s16 fade;u8 p78[2];u8 tick;u8 p7b[0x1d];s16 origin;u8 p9a[10];s16 base;u8 pa6[0x11];u8 index;} Menu7;
extern Menu7 title_scene_state;
extern s16 main_menu_row_y[],main_menu_down_deltas[],main_menu_up_deltas[];
extern void sprite_draw_id_at(s32,s16,s16,s32,s32);
extern u8 title_wrap_menu_index(u8,s32,s32);
extern void title_draw_row_frame(s32,s32,s16,s32,s32);
extern s32 title_row_x_offset(s16);
extern void title_blend_selection_sprites(s32,s16,u8,u8);
static inline s32 delta7(s32 idx){if(title_scene_state.direction>0)return (main_menu_down_deltas[idx]<<16)>>16;else {s16 neg=-main_menu_up_deltas[idx];return neg;}}
void title_menu_draw_rows(void){
Menu7*s=&title_scene_state;s32 color,base,i;u8 id; s32 offset; s16 y,y2,x; s32 h,n,idx;s32 alpha,inverse; s32 col1,col2; s32 newId; s32 my;
if(!s->alpha)return;
color=(s->alpha<<24)|0xffffff;
id=title_wrap_menu_index(s->index,-2,6);
base=(s16)(s->base-s->origin);
for(i=0;i<5;i++){
switch(s->moving){default:
if(s->direction>0)offset=main_menu_down_deltas[i];else offset=(s16)-main_menu_up_deltas[i];
offset=(s16)(offset*(12-s->tick)/12);break;
case 0:offset=0;break;
}
if(i!=2){y=base+offset+main_menu_row_y[i];title_draw_row_frame(29,292,y,8,color);y+=4;
x=title_row_x_offset(y)+292;sprite_draw_id_at((id+10)&65535,x,y,65535,color);}
id=title_wrap_menu_index(id,1,6);
}
if(s->moving){
idx=(2-s->direction)&255;y=base+main_menu_row_y[idx];
{u8 tick=s->tick;
offset=delta7(idx);
{s32 product=offset*(12-tick);offset=(s16)(product/12);}
n=12-tick;
{s32 addr=(s32)&title_scene_state; s32 drawY=y+offset; title_blend_selection_sprites(292,(s16)drawY,*(u8*)(addr+0x71),n);}}
if(s->direction>0){
newId=title_wrap_menu_index(s->selected,-2,6)+10;
my=(s16)(base+main_menu_row_y[0]);h=s->tick*-56;newId&=65535;
}else{
u8 r=title_wrap_menu_index(s->selected,2,6);
my=(s16)(base+main_menu_row_y[4]);newId=(r+10)&65535;h=s->tick*56;
}
{s32 yy=my+(s16)(h/12);
title_draw_row_frame(29,292,(s16)yy,8,color);
y2=(s16)(yy+4);}
x=title_row_x_offset(y2)+292;sprite_draw_id_at(newId,x,y2,65535,color);
y=base+main_menu_row_y[2];
offset=delta7(2);
{u8 tick=s->tick;s32 product=offset*(12-tick);s16 delta=product/12;s32 addr=(s32)&title_scene_state;s32 drawY=y+delta;title_blend_selection_sprites(292,(s16)drawY,*(u8*)(addr+0xB7),tick);}
}else{
y=base+main_menu_row_y[2];
title_draw_row_frame(29,292,y,32,color);
alpha=s->alpha;alpha*=s->fade;alpha/=255;alpha&=255;
inverse=255-alpha;col1=(alpha<<24)|0xffffff;inverse&=255;col2=(inverse<<24)|0xffffff;
title_draw_row_frame(26,292,(s16)(y+offset+8),16,col1);
{s16 fy=y+16; y2=title_row_x_offset(fy)+292; y=fy;}
if(alpha)sprite_draw_id_at((s->index+4)&65535,y2,y,65535,col1);
if(inverse)sprite_draw_id_at((s->index+10)&65535,y2,y,65535,col2);
}
}
