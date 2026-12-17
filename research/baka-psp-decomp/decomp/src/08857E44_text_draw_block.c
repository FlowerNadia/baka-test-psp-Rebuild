typedef struct {u8 pad[16];s16 ox,oy;} Line5;
typedef struct {u8 p0[4];s16 alpha;u8 p6[2];u8 scale;u8 p9;u8 align;u8 pb;u8 center;u8 pd;u8 box;u8 pf;u16 resource;u8 p12[2];Line5 lines[32];u8 p294[4];s16 x,y;} Obj5;
typedef struct {u8 *ptr;u8 pad[12];} Entry5;
typedef struct {Entry5 entries[55];u8 *font;} Table5;
extern Table5 sprite_resource_table; extern char D_00FFFFFF;
extern s32 text_block_max_columns(Obj5*,u8),text_block_row_count(Obj5*,u8),text_block_alignment_length(Obj5*,u8,u8);
extern void sprite_set_active_resource(u16),texture_bind_with_offsets(void*,s32,s32);
extern void board_draw_panel(s32,s16,s16,u16,u16,u32);
extern void text_block_draw_tile_grid(Obj5*,u8,s32,u8,u8,s16,s16,s32,u32);
void text_draw_block(Obj5 *p,u8 index,s16 ax,s16 ay,u32 color){
u8 id=index; s16 x,y;u32 c;s32 width,height; s32 i,tex;struct {u32 saved;} v;
{Line5 *line=&p->lines[id];x=ax+p->x+line->ox;y=ay+p->y+line->oy;}
c=(((u32)(p->alpha*((color&0xff000000)>>24))/255U)&65535)<<24;
c|=color&(u32)&D_00FFFFFF;
width=text_block_max_columns(p,id)&255;
height=text_block_row_count(p,id)&255;
if(p->center==1){x-=(width*p->scale)>>1;y-=(height*p->scale)>>1;}
v.saved=c;
if(p->box){v.saved=color=c;sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.font+12,0,0);board_draw_panel(0,x-8,y-8,width*p->scale,height*p->scale,c);}
{u16 r=p->resource;sprite_set_active_resource(r);texture_bind_with_offsets(sprite_resource_table.entries[r].ptr+12,0,0);}
tex=(id*p->scale)<<16;i=0;
while(i<height){
s16 off=0;
if(p->align==1){s16 t=(width-text_block_alignment_length(p,id,(u8)i))*p->scale;off=t/2;}
text_block_draw_tile_grid(p,width,1,p->scale,p->scale,x+off,y,tex,v.saved);
{u8 scale=p->scale;i++;tex+=scale<<16;y+=scale;}
}
}
