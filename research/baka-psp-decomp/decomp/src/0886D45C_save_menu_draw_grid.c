typedef struct {u8 p[0x871];s8 selected,start;u8 q[4];u8 flag;} SaveDraw;
extern SaveDraw savedata_work;
typedef struct {u8 p[0x290];u8 *ptr;} DrawTable;extern DrawTable sprite_resource_table;
extern void sprite_set_active_resource(s32),sprite_draw_id_at(u16,s16,s16,u16,s32),render_set_vertex_depth(s32),texture_bind_with_offsets(void*,s32,s32),save_menu_reset_animation(void),save_menu_draw_slot_cell(u8,s32,s32,s16,s16,s32),save_menu_draw_detail_panel(u8,s32,s8),save_menu_draw_page_tabs(s32);
void save_menu_draw_grid(void){
s16 y,x;s32 j,i,k,index,active;u8 state=((u8*)&savedata_work)[0x865];
if(state){
if(!((u8*)&savedata_work)[0x83D]||state==1||state==12||state==13||state==14||(state==18&&!savedata_work.flag)){active=0;save_menu_reset_animation();}else active=1;
x=0;y=0;render_set_vertex_depth(2);sprite_set_active_resource(41);texture_bind_with_offsets(sprite_resource_table.ptr+12,0,0);sprite_set_active_resource(0);sprite_draw_id_at(20,0,0,65535,-1);save_menu_draw_page_tabs(active);
index=savedata_work.start&255;k=0;y=124;
for(i=0;i<2;i++){x=108;for(j=0;j<5;j++){save_menu_draw_slot_cell(k,index,active,x,y,-1);x+=72;k++;index=(index+1)&255;}y+=72;}
if(active)save_menu_draw_detail_panel((s8)savedata_work.start+(s8)savedata_work.selected,-1,savedata_work.selected);
}}