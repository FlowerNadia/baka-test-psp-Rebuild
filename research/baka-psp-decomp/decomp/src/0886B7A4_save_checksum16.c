extern void*libc_copy_bytes(void*,const void*,s32);
s32 save_checksum16(s32 sum,s32 n){u8*p=(u8*)sum;sum=0x5555;if(n>0){do{u8 x=*p;p++;sum=(sum+x)&65535;n--;}while(n>0);}return ((sum<<4)|(sum>>12))&65535;}
s32 save_checksum_mismatch(u8*p,s32 n){u16 v;libc_copy_bytes(&v,(void*)((s32)p+n),2);return v!=save_checksum16((s32)p,n);}
typedef struct{u8 pad[8];s32 word;} Data;extern Data scenario_session;
typedef struct{s32 a,b,c,d;} Cache;extern Cache save_playtime_clock;
typedef struct{u8 pad[0x30];s32(*get)(void);} Ops;extern Ops scene_api;
void save_playtime_rebase(void){save_playtime_clock.a=scenario_session.word;save_playtime_clock.b=scene_api.get();}
typedef struct{u8 pad[8];u8*buffer;u8 pad2[0x865];s8 selected,page;} Menu;extern Menu savedata_work;
typedef struct{u8 pad[0x15f2];s8 page,selected;u8 rest[0x3c];} Save;extern Save system_save_live;
extern void save_merge_system_data(void*,void*,s32,s32);
void save_pack_system_data(u8 a){u8*p=savedata_work.buffer;system_save_live.selected=savedata_work.selected;system_save_live.page=savedata_work.page;if(!save_checksum_mismatch(p,0x1ffe))save_merge_system_data(p,&system_save_live,1,a);else libc_copy_bytes(p,&system_save_live,0x1630);*(u16*)(p+0x1ffe)=save_checksum16((s32)p,0x1ffe);}