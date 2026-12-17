typedef struct{u8 pad[2];u8 active;u8 tail[29];} Channel;
extern Channel D_089722A0[];
typedef struct {s16 value,flag;} Slot;
typedef struct {u32 a,b;Slot*slots;s32 count;} Resource;
extern Resource D_089587E0[];
typedef struct {void*pad[6];void(*finish)(void);void(*begin)(void);} ResourceAPI;
extern ResourceAPI scene_api;
extern s32 slot_cache_lookup_address(u8,s16),slot_cache_choose_size_class(u8,s16),slot_bank_block_address(s32,u8),slot_read_asset_step(u8,s32,u16);
extern void slot_cache_record_block(u8,s16,s32);
s32 slot_load_resource(u8 channel,u16 id){s32 index,offset;Resource*r;if(id!=65535&&D_089722A0[channel].active){if(!slot_cache_lookup_address(channel,(s16)id)){scene_api.begin();index=slot_cache_choose_size_class(channel,(s16)id);r=&D_089587E0[index];if(!slot_read_asset_step(channel,slot_bank_block_address(index,r->count),id))goto failed;slot_cache_record_block(channel,(s16)id,index);scene_api.finish();return 1;}return 1;}return 1;failed:offset=r->count;r->slots[offset].value=-2;r->slots[offset].flag=0;scene_api.begin();return 0;}