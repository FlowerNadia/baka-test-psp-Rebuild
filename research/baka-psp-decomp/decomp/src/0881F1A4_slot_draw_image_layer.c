extern u8 D_FFFFFF[];
extern u8 D_00FFFFFF[];
typedef struct{u32 tex;union{u32 word;u8 bytes[4];} col;s16 x,y;u32 z;} DrawF1;
typedef struct{u8 pad0[0x10];s32 mode[2];u32 pad18;u32 color;u8 pad20[8];u16 index[2],count;u8 pad2e[0x1b];u8 kind;u8 pad4a[13];u8 frame;u8 pad58[10];u8 part[2][8];u8 pad72[14];} StateF1;
typedef struct{u8 p0[4];u16 tiled,total;u8 p8[4];u16 rows,cols;u8 p10[10];u16 height;u8 p1c[4];u32 tex,rowstep,colstep,mask;s16 pos[512][2];} InfoF1;
typedef struct{u8 p0[8];u16 active;u16 pA;u32 pC,tex; s32 stride,x,y;u16 active2;u16 p22;u32 p24,tex2;s32 stride2,x2,y2;} AnimF1;
typedef struct{u8 p[0x18];u32 anim;u32 tail;} EntryF1;
extern DrawF1 D_08958618[7][2];
extern StateF1 D_0896AC30[];
extern InfoF1 D_0896B000[7][2];
extern EntryF1 D_089722A0[];
extern u8 D_08958030[7][2][36],D_089314E8[];
s32 slot_resolve_vertex_depth(s32);void render_set_vertex_depth(s32);void texture_bind_direct(void*,s32,s32);
void slot_set_anim_draw_context(s32,s32,s32,s32);void slot_step_layer_animation(s32,s32);
void draw_textured_tile(void*,void*,s32,s32);void draw_textured_strip_480(void*,void*);
void slot_step_and_draw_action(s32,s16,s16,u32);
#define RF(p,t,o) (*(t*)((u8*)(p)+(o)))
void slot_draw_image_layer(u8 arg0,u8 arg1,s32 arg2,s16 arg3,s16 arg4){
s16 yy=arg4,xx=arg3;s32 row;
s32 a=arg0,b=arg1;
DrawF1 *draw=&D_08958618[a][b];
InfoF1 *info=&D_0896B000[a][b];
u32 anim=D_089722A0[a].anim;
StateF1 *state=&D_0896AC30[a];
s32 result;
if(a<7){
u32 preserve;u32 color;draw->col.bytes[3]=arg2;
preserve=draw->col.word&0xff000000;
{u32 raw;color=(u32)D_00FFFFFF;raw=state->color;if(raw)color=raw&(u32)D_FFFFFF;}
draw->col.word=preserve|color;
D_0896AC30[a].mode[b]=arg2;
result=slot_resolve_vertex_depth(arg0);
if(result){
render_set_vertex_depth(result&65535);
texture_bind_direct(D_08958030[arg0][b],0,0);
if(info->height && anim){
s32 idx,part,frame;
slot_set_anim_draw_context(arg0,b,((u8*)D_0896AC30)[0x393],arg2);
slot_step_layer_animation(arg0,b);
idx=state->index[b];part=state->part[b][0];frame=state->frame;
if(idx<state->count){
AnimF1 *entry=(AnimF1*)(anim+idx*56);
if(entry->active2){
draw->tex=entry->tex2+entry->stride2*frame;
draw->x=xx+entry->x2;draw->y=yy+entry->y2-info->height;
draw_textured_tile(draw,&entry->active2,0,0);
}
if(entry->active){
draw->tex=entry->tex+entry->stride*part;
draw->x=xx+entry->x;draw->y=yy+entry->y-info->height;
draw_textured_tile(draw,&entry->active,0,0);
}
}
}
if(info->tiled){
s32 tile=0;draw->tex=info->tex;
for(row=0;row<info->rows;row++){
s32 col;
for(col=0;col<info->cols;col++){
draw->x=xx+info->pos[tile][0];draw->y=yy+info->pos[tile][1];
if(-32 < draw->x && draw->x<480)draw_textured_tile(draw,(state->kind*56+arg0*8)+D_089314E8,0,0);
tile++;
if(tile>=info->total){
slot_step_and_draw_action(arg0,xx,yy-info->height,draw->col.word);return;
}
draw->tex+=info->colstep;
}
draw->tex &=info->mask;
draw->tex +=info->rowstep;
}
}else{
s32 desc;s16 y;u32 col;s32 ofs;
draw->x=xx;draw->y=yy;
if(arg0==1){desc=(state->kind*56+arg0*8)+(s32)D_089314E8;draw_textured_strip_480(draw,(void*)desc);y=yy-info->height;col=draw->col.word;}
else {desc=(state->kind*56+arg0*8)+(s32)D_089314E8;draw_textured_tile(draw,(void*)desc,0,0);y=yy-info->height;col=draw->col.word;}
slot_step_and_draw_action(arg0,xx,y,col);
}
}
}
}
