typedef struct {s16 x,y;} Point;
typedef struct RenderState {u8 pad0[20];s16 alpha;u8 pad16[33];u8 count;u8 pad38[12];u8 ids[4];u8 pad48[1541];u8 flag,unused64e,mode;u8 pad650[4];s16 fade,textFade;u8 pad658,timer;u8 pad65a[2];u8 selection[4],active[4],ready[4];u8 pad668[12];s16 highlight[4],enabled[4],smallAlpha[4];Point coords[4];} RenderState;
typedef struct {void *main;u8 pad4[1612];void *dialog;} DrawTable;
extern u8 D_00FFFFFF[];
extern RenderState setup_scene_state;extern DrawTable sprite_resource_table;
void render_set_vertex_depth(s32);void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_id_at(u16,s32,s16,u16,u32);void sprite_draw_id_uv_offset_at(u16,s32,s16,s16,u16,u32);void sprite_draw_x_advance_at(u16,s16,s16,s16,u16,u32);void sprite_draw_horizontal_strip_at(u16,u16,u16,u16,u16,u32);
void setup_step_character_sprite_frame(u8);void setup_draw_character_sprite(u16,u8,s16,s16,u32);void setup_step_character_animation(u8);void setup_draw_animated_character(u8,s16,s16,u32);void setup_draw_help_rows(s32,s32,s32,s32,s32,u32,s32,s32);

void setup_draw_turn_order_panel(void){
RenderState *g=&setup_scene_state,*pos,*row;union {DrawTable *ptr;u32 address;} tableCache;u32 color,c; s32 i,row3,tile,den,id,next,origin;s16 x,y;
if(g->alpha){
color=((u32)(u8)g->alpha<<24)|(u32)D_00FFFFFF;
render_set_vertex_depth(5);sprite_set_active_resource(0);texture_bind_with_offsets((u8*)sprite_resource_table.main+12,1,1);
sprite_draw_id_at(33,324,18,65535,color);
sprite_set_active_resource(101);tableCache.address=(u32)&sprite_resource_table;texture_bind_with_offsets((u8*)sprite_resource_table.dialog+12,1,1);
x=256-g->count*55; i=0;y=158;
if(i<g->count){row3=0;do{sprite_draw_id_uv_offset_at(105,row3,x,y,65535,color);x+=110;i++;row3+=0x280000;}while(i<g->count);}
{u8 who=0;pos=0;s32 j=0;
if(j<g->count){pos=g;den=255;row=pos;do{
RenderState *entry=(RenderState*)(j+(u32)g);u8 active=entry->active[0];who=entry->ids[0];
if(active){setup_step_character_sprite_frame(who);setup_draw_character_sprite(104,who,pos->coords[0].x,pos->coords[0].y,((u32)(u8)g->alpha<<24)|(u32)D_00FFFFFF);
if(row->highlight[0])setup_draw_character_sprite(105,who,pos->coords[0].x,pos->coords[0].y,((u32)(u8)(g->alpha*row->highlight[0]/den)<<24)|(u32)D_00FFFFFF);
}else if(entry->ready[0]){c=((u32)(u8)g->alpha<<24)|(u32)D_00FFFFFF;setup_step_character_animation(who);setup_draw_animated_character(who,(s16)(pos->coords[0].x-36),(s16)(pos->coords[0].y-28),c);}
j++;pos=(RenderState*)((u8*)pos+4);row=(RenderState*)((u8*)row+2);
}while(j<g->count);}
}
{DrawTable *t=tableCache.ptr;origin=256;sprite_set_active_resource(101);texture_bind_with_offsets((u8*)t->dialog+12,1,1);}
i=0;x=origin-g->count*55;
if(i<g->count){den=255;row3=(s32)g;tile=0;do{
RenderState *item;
{DrawTable*t=tableCache.ptr;sprite_set_active_resource(101);texture_bind_with_offsets((u8*)t->dialog+12,1,1);}
{u32 col=((u32)(u8)g->alpha<<24)|(u32)D_00FFFFFF;s16 xx=x+54;s16 yy=176;sprite_draw_id_uv_offset_at(106,tile,xx,yy,65535,col);}
if(((RenderState*)row3)->enabled[0]){
item=(RenderState*)(i+(u32)g);
if(!item->selection[0]){
next=g->timer+1;g->timer=next;if((next&255)>=40)g->timer=0;
if(g->timer<26){
{u16 xx=x+4;u16 yy=202;sprite_draw_horizontal_strip_at(50,xx,yy,48,65535,((u32)(u8)(g->alpha*((RenderState*)row3)->smallAlpha[0]/den)<<24)|(u32)D_00FFFFFF);}
c=((u32)(u8)(g->alpha*((RenderState*)row3)->enabled[0]/den)<<24)|(u32)D_00FFFFFF;
{s32 sx=(x+17)<<16;sx>>=16;{s16 yy=204;sprite_draw_id_at(49,sx,yy,65535,c);}{s16 xx=x+28;s16 yy=82;sprite_draw_id_at(12,xx,yy,65535,c);}}
}
}else{
{u16 xx=x+4;u16 yy=202;sprite_draw_horizontal_strip_at(50,xx,yy,48,65535,((u32)(u8)(g->alpha*((RenderState*)row3)->smallAlpha[0]/den)<<24)|(u32)D_00FFFFFF);}
id=(u8)(item->selection[0]-1);c=((u32)(u8)(g->alpha*((RenderState*)row3)->enabled[0]/den)<<24)|(u32)D_00FFFFFF;
{s16 xx=x+21;y=204;sprite_draw_id_at(45,xx,y,65535,c);sprite_draw_id_at((u16)(id+46),(s16)(x+52),y,65535,c);}
}}
x+=110;i++;row3+=2;tile+=0x180000;
}while(i<g->count);}
if(g->fade){
c=((u32)(u8)(g->alpha*g->fade/255)<<24)|(u32)D_00FFFFFF;
sprite_set_active_resource(0);texture_bind_with_offsets((u8*)sprite_resource_table.main+12,1,1);
sprite_draw_x_advance_at(38,86,0,126,65535,c);sprite_draw_id_at(39,86,126,65535,c);sprite_draw_x_advance_at(40,244,118,126,65535,c);sprite_draw_id_at(41,362,126,65535,c);sprite_draw_x_advance_at(42,86,394,126,65535,c);
}
if(g->flag && g->textFade>0){
c=((u32)(u8)(g->alpha*g->textFade/255)<<24)|(u32)D_00FFFFFF;
switch((s32)g->mode){
case 0:setup_draw_help_rows(140,136,18,18,0,c,0,255);break;
case 1:sprite_set_active_resource(0);texture_bind_with_offsets((u8*)sprite_resource_table.main+12,1,1);sprite_draw_id_at(47,382,234,65535,c);sprite_draw_id_at(53,400,234,65535,c);break;
case 2:sprite_set_active_resource(0);texture_bind_with_offsets((u8*)sprite_resource_table.main+12,1,1);sprite_draw_id_at(46,408,234,65535,c);sprite_draw_id_at(54,426,234,65535,c);break;
}
}
}
}