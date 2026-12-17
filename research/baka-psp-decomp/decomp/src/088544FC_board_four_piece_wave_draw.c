typedef struct {s16 a,alpha;u8 pad[8];} State544; extern State544 board_four_piece_wave_state[]; extern s32 sprite_resource_table[];extern u8 D_007400B8[],D_00FFFFFF[];
extern void sprite_set_active_resource(s32);extern void texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_tile_at(s32,void*,s16,s16,s32,s32);
void board_four_piece_wave_draw(void){
State544 *base=board_four_piece_wave_state;State544 *p; u8 *pos; s16 alpha,v,y; s32 i;
pos=D_007400B8;y=142;
sprite_set_active_resource(74);texture_bind_with_offsets((u8*)sprite_resource_table[0x128]+12,0,0);
i=0;
do{v=base[i+1].a;alpha=255-v*255/20;
sprite_draw_tile_at(282,pos,y,(s16)(112-v),65535,((s16)(alpha*base[0].alpha/255)<<24)|(s32)D_00FFFFFF);
y+=50;pos+=50;i++;
}while(i<4);
}