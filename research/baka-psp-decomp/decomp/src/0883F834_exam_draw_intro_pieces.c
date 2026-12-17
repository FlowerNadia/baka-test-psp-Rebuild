void sprite_set_active_resource(s32); void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_tile_at(s32,u32,s16,s16,u32,u32);
extern u8 D_00FFFFFF[], D_01940034[];
extern struct {u8 pad[0x4A0]; u8 *p;} sprite_resource_table;
typedef struct {u8 pad[10];s16 alpha;u8 pad2[64];struct {s16 y;u16 alpha;u8 pad[8];} item[4];} Obj;
void exam_draw_intro_pieces(Obj *a,s16 xx,s16 yy0,u32 color){
 s16 y=yy0;
 s32 i=0;
 s16 x=xx;
 u32 tex=0x1940000;
 u32 rgb=color&(u32)D_00FFFFFF;
 sprite_set_active_resource(74);
 texture_bind_with_offsets(sprite_resource_table.p+12,1,1);
 do{
 s32 alpha=a->item[i].alpha*a->alpha/255;
 s16 yy=y-a->item[i].y;
 sprite_draw_tile_at(0x120,tex,x,yy,0xFFFF,(alpha<<24)|rgb);
 tex+=0x34;x+=46;i++;
 }while(i<4);
}