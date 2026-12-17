typedef struct {u8 pad[5];u8 index;u8 pad6[2];u8 active;} DrawEntry;
typedef struct {u8 pad[8];s16 alpha;} DrawState;
typedef struct {u8 pad[0x470];s32 resource;} DrawTable;
extern DrawState D_08B0FEF8;extern DrawTable sprite_resource_table;extern u8 D_FFFFFF;
DrawEntry*battle_get_fighter(u8);void sprite_set_active_resource(s32);void texture_bind_with_offsets(s32,s32,s32);void sprite_draw_tile_at(s32,s32,s32,s32,s32,s32);
void battle_draw_entrance_effect(u8 a){DrawEntry*p=battle_get_fighter(a);s32 color=(D_08B0FEF8.alpha<<24)|(u32)&D_FFFFFF;if(p->active){s32 v;sprite_set_active_resource(71);texture_bind_with_offsets(sprite_resource_table.resource+12,0,0);v=(p->index<<7)+0xc80000;if(a==0){sprite_draw_tile_at(395,v,56,96,65535,color);}else{sprite_draw_tile_at(395,v,296,96,65535,color);}}}