extern u8 snapshot_menu_state[];extern void *sprite_resource_table[];extern u8 D_00FFFFFF[];
extern void solid_rect_begin(s32,s32),solid_rect_draw_xywh(s32,s32,s32,s32,s32),snapshot_draw_bank_panel(s32,s32,s32,s32),sprite_set_active_resource(s32),texture_bind_direct(void*,s32,s32),sprite_draw_id_at(u16,s32,s32,u16,s32),sprite_dialog_draw(void);
#define H(o) (((s16*)p)[(o)/2])
void snapshot_menu_draw(void){u8*p=snapshot_menu_state;s32 c,a;
if(p[1]==1){
a=(H(0x16)*192/255)<<24;c=H(0x18)|(H(0x1a)<<8)|(H(0x1c)<<16);solid_rect_begin(a|c,0);
solid_rect_draw_xywh(0,0,480,272,((s32*)p)[9]);
c=(H(0x16)<<24)|(s32)D_00FFFFFF;
snapshot_draw_bank_panel(0,0,0,c);snapshot_draw_bank_panel(1,0,100,c);sprite_set_active_resource(1);
texture_bind_direct((u8*)sprite_resource_table[4]+12,0,0);
sprite_draw_id_at(13,0,12,65535,c);sprite_draw_id_at((u16)(p[16]+14),80,12,65535,c);sprite_draw_id_at(16,368,18,65535,c);sprite_draw_id_at(17,420,18,65535,c);
if(p[3]==1)sprite_dialog_draw();
}}