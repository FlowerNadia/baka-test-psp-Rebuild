extern u8 savedata_work[];
extern void(*save_menu_phase_handlers[20])(void);
extern void save_menu_draw_if_active(u8);
extern s32(*pad_api[14])(s32);
typedef struct{u8 data[0xDFD];u8 valid;u16 checksum;} SaveBlock;
extern SaveBlock snapshot_staging_buffer,snapshot_slot_banks[2][4];
extern s32 save_checksum16(void*,s32);
void save_menu_tick(void){save_menu_phase_handlers[savedata_work[0x865]]();save_menu_draw_if_active(savedata_work[0x875]);}
u8 snapshot_shortcut_pressed(void){s32 a=pad_api[4](0),b=pad_api[5](0);if((b==0x201&&a==0x200)||(b==0x101&&a==0x100))return 1;return 0;}
u8 snapshot_validate_staging(void){if(snapshot_staging_buffer.valid==1&&save_checksum16(&snapshot_staging_buffer,0xDFC)==snapshot_staging_buffer.checksum)return 1;return 0;}
u8 snapshot_validate_slot(u8 a,u8 b){if(a<2&&b<3){SaveBlock*p=&snapshot_slot_banks[a][b];if(p->valid==1&&save_checksum16(p,0xDFC)==p->checksum)return 1;}return 0;}