extern u8 savedata_work[],savedata_game_id[],savedata_directory_name[];extern void libc_copy_cstring_padded(void*,void*,s32);
void savedata_set_game_and_slot_ids(void){u8*p=savedata_work;libc_copy_cstring_padded(p+0x4c,savedata_game_id,12);libc_copy_cstring_padded(p+0x5c,savedata_directory_name,19);p[0x58]=0;p[0x6f]=0;}
#define F(o) (*(s32*)(savedata_work+(o)))
void savedata_attach_media(void){s32 p=F(4);if(p){F(0x594)=p;F(0x598)=0x4dec;F(0x59c)=0x4dec;F(0x5a4)=0;F(0x5a8)=0;F(0x5ac)=0;F(0x5b4)=p+0x4dec;F(0x5b8)=0x286fc;F(0x5bc)=0x286fc;F(0x5c4)=0;F(0x5c8)=0;F(0x5cc)=0;}}
extern s32 sceUtilitySavedataInitStart(void*);extern void savedata_update_callback(void);
extern struct{u8 pad[0x24];void(*cb)(s32,void(*)(void));} game_runtime_api;
s32 savedata_start(void){if(!sceUtilitySavedataInitStart(savedata_work+0x10)){game_runtime_api.cb(0,savedata_update_callback);return 1;}return 0;}