typedef struct {u8 pad[0x4c];u16 crc;} Head;
typedef struct {u8 p0[8];u8*data;u8 pc[0x867];u8 slot;u8 p874[3];s8 loaded;} Global;
extern Global savedata_work;extern u8 system_save_live[],scenario_session[];
s32 save_checksum_mismatch(void*,s32);void save_merge_system_data(void*,void*,s32,s32);void scenario_reset_session(s32);void libc_copy_bytes(void*,void*,s32);void save_playtime_rebase(void);
s32 save_restore_selected_slot(void){
u8*header=savedata_work.data+0x2000;
u16 stored=*(u16*)(savedata_work.data+savedata_work.slot*0x1200+0x51fe);
u8 err=save_checksum_mismatch(savedata_work.data,0x1ffe);
u8*block;
err+=save_checksum_mismatch(savedata_work.data+savedata_work.slot*0x1200+0x4000,0x11fe);
err+=((Head*)(header+savedata_work.slot*0x50))->crc!=stored;
block=savedata_work.data+savedata_work.slot*0x1200+0x4000;
err+=*(s32*)block==-1;
if(!err){save_merge_system_data(system_save_live,savedata_work.data,1,1);scenario_reset_session(0);libc_copy_bytes(scenario_session,block,0xdfc);save_playtime_rebase();savedata_work.loaded=1;return 1;}return 0;
}
