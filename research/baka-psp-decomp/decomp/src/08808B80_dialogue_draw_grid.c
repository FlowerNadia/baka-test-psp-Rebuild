typedef struct {u16 u,v;s32 color;s16 x,y;u8 pad[100];} Draw;
typedef struct {u16 a,b,w,h;u8 pad[48];} Tex;
typedef struct {u8 pad[0x2c4];u16 widths[8];u16 height;u8 gap[0xc58-0x2d6];s16 x,y;} Config;
extern Config dialogue_script_state;extern u8 scenario_session[3584],dialogue_texture_slots[480];extern Draw dialogue_tile_draw_params;extern Tex dialogue_tile_sizes;
extern void render_set_vertex_depth(s32);extern void texture_bind_with_offsets(void*,s32,s32);extern void dialogue_draw_label(s32,s32,s16,s32);extern void draw_textured_tile(void*,void*,s32,s32);
void dialogue_draw_grid(u8 a,s32 color,s16 x,s16 y,s16 offset,u16 param){
s32 cfgx=dialogue_script_state.x; s32 cfgy=dialogue_script_state.y;s16 startx=cfgx+x+offset+63;
s32 ywide=cfgy+y+offset+199;
u16 savew,saveh;s16 idx=-1;s16 yy=ywide;s32 col,total,row;
render_set_vertex_depth(7);texture_bind_with_offsets(dialogue_texture_slots+a*48+12,1,1);
if(offset==0)dialogue_draw_label(a,color,x,param);
savew=dialogue_tile_sizes.w;saveh=dialogue_tile_sizes.h;
dialogue_tile_draw_params.u=0;dialogue_tile_draw_params.color=color;dialogue_tile_draw_params.v=0;dialogue_tile_draw_params.y=yy;
total=0;row=0;
do{dialogue_tile_draw_params.u=0;dialogue_tile_draw_params.x=startx;col=0;
do{if(idx<7){if(total==scenario_session[idx+0x115])idx++;if(idx<0)goto skip;}
else idx=7;
dialogue_tile_sizes.w=scenario_session[idx+0x104]&255;
dialogue_tile_sizes.h=scenario_session[idx+0x10c]&255;
draw_textured_tile(&dialogue_tile_draw_params,&dialogue_tile_sizes,0,0);
dialogue_tile_draw_params.u+=18;dialogue_tile_draw_params.x+=dialogue_script_state.widths[idx];
skip:col++;total++;
}while(col<22);
dialogue_tile_draw_params.v+=18;dialogue_tile_draw_params.y+=dialogue_script_state.height;row++;
}while(row<3);
dialogue_tile_sizes.w=savew;dialogue_tile_sizes.h=saveh;
}