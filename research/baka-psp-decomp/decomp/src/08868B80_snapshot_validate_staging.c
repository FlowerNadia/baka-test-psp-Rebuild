typedef struct{u8 pad[0xDFD];u8 valid;u16 checksum;} SaveBlock;
extern SaveBlock snapshot_staging_buffer;
s32 save_checksum16(void*,s32);
u32 snapshot_validate_staging(void){SaveBlock*p=&snapshot_staging_buffer;if(p->valid==1){if(save_checksum16(p,0xDFC)==p->checksum)return 1U;}return 0;}