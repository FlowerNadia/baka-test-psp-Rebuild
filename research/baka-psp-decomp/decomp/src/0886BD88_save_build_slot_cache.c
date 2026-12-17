typedef struct {u8 pad[8];u8 *data;u8 pad2[0x864];u8 id;s8 a,b;} SaveState;
typedef struct {u8 pad[0x10];u8 a,b,c,id,valid;} SelectState;
typedef struct {s32 id;u8 pad[0x38];s16 check;u8 tail[0x12];} SaveRec;
extern SaveState savedata_work;extern SelectState game_runtime_flags;extern u8 system_save_live[];extern SaveRec save_slot_cache[];
s32 save_checksum_mismatch(void*,s32);void save_merge_system_data(void*,void*,s32,s32);void libc_copy_bytes(void*,void*,s32);
void save_build_slot_cache(void){
u8 *data=savedata_work.data;u8 *src=data+0x2000;SaveRec *dst;u8 *read;s32 i,result,empty;
result=save_checksum_mismatch(data,0x1ffe);dst=save_slot_cache;if(result==0) {
save_merge_system_data(system_save_live,data,0,0);
if(game_runtime_flags.valid==0 || game_runtime_flags.id!=savedata_work.id){
savedata_work.a=data[0x15f3];savedata_work.b=data[0x15f2];
if(game_runtime_flags.valid==0){game_runtime_flags.a=savedata_work.a;game_runtime_flags.b=savedata_work.b;}
game_runtime_flags.valid=1;
}else if(game_runtime_flags.id==savedata_work.id) {savedata_work.a=game_runtime_flags.a;savedata_work.b=game_runtime_flags.b;}
if(savedata_work.a<0 || savedata_work.a>=100){savedata_work.b=0;savedata_work.a=0;}
if(savedata_work.b<0 || savedata_work.b>=100){savedata_work.b=0;savedata_work.a=0;}
}
i=0;read=0;empty=-1;dst=i+save_slot_cache;read=src+i*80;
do{libc_copy_bytes(dst,read,80);dst->check=save_checksum_mismatch(read,78)+1;if(dst->id==empty)dst->check=0;i++;dst++;read+=80;}while(i<100);
}