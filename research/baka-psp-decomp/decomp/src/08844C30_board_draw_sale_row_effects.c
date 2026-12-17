typedef struct {s16 x,y;} Pair;
typedef struct {u8 pad[86];s16 value;} CellA;typedef struct {u8 pad[126];s16 value;} CellB;
typedef struct {s16 z,alpha;u8 p4;s8 start;u8 p6[2];u8 type;u8 p9[3];} Sub;
typedef struct {s16 z,alpha;u8 p4[4];Sub sub;u8 ids[64];} Root;
typedef struct {u8 pad[0x370];u8 *p;} Table;
extern Root board_sale_menu_state;extern Table sprite_resource_table;
extern Pair board_sale_effect_offsets_81[],board_sale_effect_offsets_80[];
extern f32 (*D_0893C00C[])(s32);
extern char D_00FFFFFF[];
extern u8 board_sale_visible_rows(void);extern s32 board_find_group_owner(s32),board_tile_group(u8);
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_id_at(s32,s16,s16,s32,u32);
void board_draw_sale_row_effects(void){
 Root *root=&board_sale_menu_state;Sub *sub=&root->sub;Pair pos={0,0};s16 y=0;s32 i,j;u8 count;u32 color;
 count=board_sale_visible_rows();
 i=0;
 color=((sub->alpha*root->alpha/255)<<24)|(u32)D_00FFFFFF;
 sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.p+12,0,0);
 for(;i<count;i++){
  if(board_find_group_owner(board_tile_group(root->ids[i+root->sub.start]))==sub->type){
   for(j=0;j<10;j++){
    u16 v;u32 c;
    pos=board_sale_effect_offsets_81[j];
    v=(s32)(D_0893C00C[3]((u8)((CellA*)((i+sub->start)*68+j*4+(u32)root))->value)*255.0f);
    c=((((color&0xFF000000)>>24)*v/255)<<24)|(color&(u32)D_00FFFFFF);
    sprite_draw_id_at(81,pos.x,(s16)(pos.y+y),0xFFFF,c);
   }
   for(j=0;j<7;j++){
    u16 v;u32 c;
    pos=board_sale_effect_offsets_80[j];
    v=(s32)(D_0893C00C[3]((u8)((CellB*)((i+sub->start)*68+j*4+(u32)root))->value)*255.0f);
    c=((((color&0xFF000000)>>24)*v/255)<<24)|(color&(u32)D_00FFFFFF);
    sprite_draw_id_at(80,pos.x,(s16)(pos.y+y),0xFFFF,c);
   }
  }
  y+=22;
 }
}
