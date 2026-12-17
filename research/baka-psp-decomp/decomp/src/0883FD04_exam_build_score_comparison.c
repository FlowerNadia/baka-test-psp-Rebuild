typedef struct {u8 pad0[4];u8 id;u8 pad5[12];u8 pos;u8 pad12[22];u32 amount;} ObjFD;
typedef struct {u8 pad[10];u16 amount;} InfoFD;
typedef struct {u8 pad[0x134];s32 handle;} RenderFD;
typedef struct {u8 pad[0x3c0];s32 font;} ResourcesFD;
extern RenderFD board_scene_state;extern ResourcesFD sprite_resource_table;
extern u8 board_player_table[],D_00041000[];extern u8 *asset_shared_scratch;
extern InfoFD *items_get_or_default(void*,u8);
extern void text_block_init(s32,s32,s32,s32,s32,s32),text_block_append_string(s32,s32,s32,s32,s32),text_block_build_texture(s32);
extern s32 resource_get_slice_ptr(s32);
extern void font_render_to_texture(void*,s32,s32,s32,void*,s32,s32,s32);
static inline void append92(u16*b,u8*c){b[(*c)++]=0x92;}
static inline void append9c0(u16*b,u8*c){b[(*c)++]=0x9c0;}
static inline void append0(u16*b,u8*c){b[(*c)++]=0;}
static inline void append67(u16*b,u8*c){b[(*c)++]=0x67;}
void exam_build_score_comparison(ObjFD*p){
u8 *count;u16 total;u16 *buffer,*dst;u32 divisor,number;u8 pos;void*draw;s32 font;
total=items_get_or_default(board_player_table,p->id)->amount;
buffer=(u16*)asset_shared_scratch;
text_block_init(board_scene_state.handle,0,14,132,184,61);
number=p->amount;
if(number<total){text_block_append_string(board_scene_state.handle,0,100,10,10);}
else if(number==total){text_block_append_string(board_scene_state.handle,0,102,38,10);}
else {text_block_append_string(board_scene_state.handle,0,101,10,10);}
text_block_build_texture(board_scene_state.handle);
p->pos=0;divisor=10000;
do{
if(total/divisor!=0){buffer[p->pos]=(total/divisor)%10U+0x92;p->pos++;}else buffer[p->pos]=0;
divisor=((s32)divisor/10)&65535;
}while((s32)divisor>0);
if(total==0){append92(buffer,&p->pos);}
append9c0(buffer,&p->pos);
append0(buffer,&p->pos);
append67(buffer,&p->pos);
divisor=10000;append0(buffer,&p->pos);
do{number=p->amount;
if(number/divisor!=0){buffer[p->pos]=(number/divisor)%10U+0x92;p->pos++;}else buffer[p->pos]=0;
divisor=((s32)divisor/10)&65535;
}while((s32)divisor>0);
append9c0(buffer,&p->pos);buffer[p->pos]=0xffff;
draw=asset_shared_scratch+(u32)D_00041000;font=sprite_resource_table.font;
font_render_to_texture(buffer,font,0,0,draw,resource_get_slice_ptr(9),14,0);
}