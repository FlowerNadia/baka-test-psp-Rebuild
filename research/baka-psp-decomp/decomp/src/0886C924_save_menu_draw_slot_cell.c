typedef struct {u8 p[0x871];s8 selected;} G6;
typedef struct {u8*p;u8 pad[12];} Entry6;
typedef struct {u8 p[0x2d];u8 icon;u8 pad[34];} R6;
extern G6 savedata_work;extern Entry6 sprite_resource_table[];extern u8 system_save_live[];extern R6 save_slot_cache[];
extern u8 D_00500038[],D_00500070[],D_4BFFFFFF[];
void render_set_vertex_depth(s32);void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);void save_menu_draw_cell_frame(s16,s16,s32,u32);
void sprite_draw_id_at(s32,s16,s16,s32,u32);void ui_draw_three_digits_at(s32,s32,s16,s16,u32,s32);s32 save_slot_is_displayable(s32);
void sprite_draw_tile_at(s32,void*,s16,s16,s32,u32);
void save_menu_draw_slot_cell(s32 a,s32 b,s32 enabled,s32 ax,s32 ay,u32 color){
s32 id=a&255,index=b&255,visible=enabled&255;s16 x=ax,y=ay;s32 selected=(id==savedata_work.selected);s16 x6,y6;s32 y18;u32 total;u8 icon;u8*src;R6*r;
render_set_vertex_depth(4);
if(visible){
s32 bank=selected+35;sprite_set_active_resource(bank);texture_bind_with_offsets(sprite_resource_table[bank].p+12,0,0);
save_menu_draw_cell_frame(x,y,selected,color);x6=x+6;y6=y+6;
sprite_draw_id_at(0,x6,y6,65535,color);
ui_draw_three_digits_at(3,index+1,(s16)(x+22),y6,color,3);
visible=save_slot_is_displayable(index);y18=y+18;
if(visible){
total=system_save_live[0x15f2]+system_save_live[0x15f3];r=&save_slot_cache[index];
if(total!=index)goto skipMarker;
sprite_draw_id_at(15,(s16)(x+4),(s16)(y+4),65535,color);
skipMarker:;
sprite_set_active_resource(35);texture_bind_with_offsets(sprite_resource_table[35].p+12,0,0);
src=D_00500070;icon=r->icon;if(icon!=255)src=(u8*)(((s32)icon%4)*56+((s32)icon/4)*0x280000);
sprite_draw_tile_at(16,src,x6,y18,65535,color);
}else{
sprite_set_active_resource(35);texture_bind_with_offsets(sprite_resource_table[35].p+12,0,0);
sprite_draw_tile_at(16,D_00500038,x6,y18,65535,color);
if(id!=savedata_work.selected){sprite_set_active_resource(36);texture_bind_with_offsets(sprite_resource_table[36].p+12,0,0);sprite_draw_tile_at(16,D_00500038,x6,y18,65535,(u32)D_4BFFFFFF);}
}
}}
