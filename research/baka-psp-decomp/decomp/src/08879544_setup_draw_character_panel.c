typedef union DrawState {u8 bytes[1728]; struct {u8 pad[14];s16 alpha;} f;} DrawState;
extern DrawState setup_scene_state;
extern u8 D_00FFFFFF;
extern u8 *sprite_resource_table;
extern void render_set_vertex_depth(s32);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_id_at(s32,s32,s32,s32,u32);
extern void setup_draw_character_help(u8,s32);
extern void setup_draw_character_slot(s32,s32,u8,s32);
extern void setup_draw_character_cell(s32,s32,s32,s32,s32);
#define B state->bytes
static inline __attribute__((always_inline)) void drawall(s32 row,s32 col,DrawState *state,s32 alpha,s32 k,s32 id){
s32 color,i,level;
if(alpha!=0){
alpha&=255;color=(alpha<<24)|(u32)&D_00FFFFFF;
render_set_vertex_depth(5);sprite_set_active_resource(0);texture_bind_with_offsets(sprite_resource_table+12,1,1);
sprite_draw_id_at(30,246,18,65535,color);sprite_draw_id_at(32,382,18,65535,color);
if(B[4]==0)setup_draw_character_help(B[0x35],alpha);
else {
for(i=0;i<B[0x37];i++){
if(i==B[0x36])setup_draw_character_slot(i&255,0,B[0x35],(alpha*255/255)&255);
else if(i<B[0x36]){
level=192;if(B[0x3a]==1)level=255;
{u8 item=B[0x44+i];u8 slot=i;setup_draw_character_slot(slot,1,item,(alpha*level/255)&255);}
}else setup_draw_character_slot(i&255,2,255,(alpha*192/255)&255);
}}
id=0;row=0;col=0;
do {
k=row&255;
do {
if(id==B[0x35])setup_draw_character_cell(k,col&255,0,id,alpha);
else{
i=0;
for(;i<B[0x36];i++){
if(id==B[0x44+i]){setup_draw_character_cell(k,col&255,1,id,alpha);break;}
}
if(i==B[0x36])setup_draw_character_cell(k,col&255,2,id,alpha);
}
id=(id+1)&255;col++;
}while(col<3);
row++;col=0;
}while(row<3);
}}
void setup_draw_character_panel(void){drawall(0,0,&setup_scene_state,setup_scene_state.f.alpha,0,0);}