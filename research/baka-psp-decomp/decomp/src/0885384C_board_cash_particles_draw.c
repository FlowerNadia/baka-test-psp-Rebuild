typedef struct {u8 unused0,enabled,pad2[2],count,pad5[7];s16 x,y;u8 active,pad11;s16 alpha;s8 state;} DrawRecord;
extern DrawRecord board_cash_particle_state;
typedef struct {u8 pad[0x4a0];u8 *object;} Assets;
extern Assets sprite_resource_table;
extern u8 D_00FFFFFF;
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_id_at(s32,s16,s16,s32,u32);
void board_cash_particles_draw(void){DrawRecord*p;s32 i;u16 id;if(board_cash_particle_state.enabled){sprite_set_active_resource(74);texture_bind_with_offsets(sprite_resource_table.object+12,0,0);i=0;if(i<board_cash_particle_state.count){p=0;id=65535;p=&board_cash_particle_state;do{if(p->active&&p->state<=0)sprite_draw_id_at(287,p->x,p->y,id,(p->alpha<<24)|(u32)&D_00FFFFFF);i++;p=(DrawRecord*)((u8*)p+16);}while(i<board_cash_particle_state.count);}}}