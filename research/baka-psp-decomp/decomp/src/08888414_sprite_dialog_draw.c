extern char D_00FFFFFF;
typedef struct {char pad[0x58];s16 alpha,bg;u8 p5c,style,index;char p5f[4];u8 effect;char p64[4];u16 width;char p6a[6];s32 mode;} State;
extern State sprite_dialog_state;
typedef struct {char pad[4];s16 x,y;char p8[12];s16 offset;char p16[2];u16 ids[8];} Entry;
extern Entry sprite_dialog_descriptors[];
extern struct {char pad[20];void(*draw)(s32,s32,s32);} window_api;
extern void(*sprite_dialog_draw_handlers[])(s32);
extern struct {char pad[64];u8 *ptr;} sprite_resource_table;
void render_set_vertex_depth(u16);void solid_rect_begin(s32,u16);void solid_rect_draw_xywh(s32,s32,s32,s32,s32);void sprite_set_active_resource(s32);void texture_bind_direct(void*,s32,s32);void sprite_dialog_draw_piece(u16,s16*,s16,s32);
void sprite_dialog_draw(void){
s32 color,i;s16 x,y;Entry *e=0;u16 id;
if(sprite_dialog_state.index<50 && sprite_dialog_state.style && sprite_dialog_state.alpha){
render_set_vertex_depth(sprite_dialog_state.mode&65535);
color=(sprite_dialog_state.alpha<<24)|(s32)&D_00FFFFFF;
e=&sprite_dialog_descriptors[sprite_dialog_state.index];
if(sprite_dialog_state.bg){solid_rect_begin(sprite_dialog_state.bg<<24,65535);solid_rect_draw_xywh(0,0,480,272,sprite_dialog_state.mode);}
window_api.draw(sprite_dialog_state.style,color,9);
if(sprite_dialog_state.effect && sprite_dialog_state.effect<13)sprite_dialog_draw_handlers[sprite_dialog_state.effect](color);
sprite_set_active_resource(4);texture_bind_direct(sprite_resource_table.ptr+12,0,0);
x=e->x-(s32)sprite_dialog_state.width/2+e->offset+12;y=e->y+12;
for(i=0;i<8;i++){id=e->ids[0];if(id<83)sprite_dialog_draw_piece(id,&x,y,color);e=(Entry*)((char*)e+2);}
}
}