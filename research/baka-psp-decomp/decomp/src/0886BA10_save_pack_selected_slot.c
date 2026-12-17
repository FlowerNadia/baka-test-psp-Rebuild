typedef struct {u32 w[15];} SaveHeader23;
typedef struct { SaveHeader23 header; u16 flag; u8 pad[14]; u16 checksum, headerChecksum; } SaveSlot23;
typedef struct {u8 pad[8]; u8 *data; u8 gap[0x867]; u8 slot;} SaveState23;
extern SaveState23 savedata_work;
extern SaveHeader23 scenario_session;
extern void save_pack_system_data(s32);
extern s32 sceRtcGetCurrentClockLocalTime(void*);
extern s32 save_playtime_get_ticks(void);
extern void libc_copy_bytes(void*,void*,s32);
extern u16 save_checksum16(void*,s32);
void save_pack_selected_slot(s32 arg0) {
u8 id=arg0;
u8 *p=savedata_work.data+savedata_work.slot*0x1200+0x4000;
SaveSlot23 *slots=(SaveSlot23*)(savedata_work.data+0x2000);
save_pack_system_data(id);
sceRtcGetCurrentClockLocalTime((u8*)&scenario_session+0x1C);
scenario_session.w[2]=save_playtime_get_ticks();
libc_copy_bytes(p,&scenario_session,0xDFC);
*(u16*)(p+0x11FE)=save_checksum16(p,0x11FE);
slots[savedata_work.slot].header=scenario_session;
slots[savedata_work.slot].flag=1;
slots[savedata_work.slot].checksum=*(u16*)(p+0x11FE);
slots[savedata_work.slot].headerChecksum=save_checksum16(&slots[savedata_work.slot],0x4E);
}