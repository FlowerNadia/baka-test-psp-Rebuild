typedef struct {u8 p[6];s16 refs;u8 q[16];} R;
typedef struct {u16 id;u16 pad;void *ptr;u8 p[8];} Slot;
typedef struct {R r[9];Slot slot[12];u8 pad[10];u8 current;} State;
extern State blc_cache;
extern s32 blc_find_cached_id(s32);
extern void blc_entry_detach(s32);
extern void blc_entry_upload_palette(s32,s32,s32);
extern void memset(void*,s32,s32);
s32 blc_entry_attach(u16 a,u16 b,void *p,u8 flag){
 s32 result;u16 invalid;
 if(a<9 && b<12 && p){
 result=blc_find_cached_id(a);blc_cache.current=result;result&=255;invalid=65535;
 if(result!=invalid){
 if(blc_cache.slot[b].id!=invalid)goto check;
 goto update;
 }}
 return 0;
check:
 if(blc_cache.slot[b].id!=blc_cache.current)blc_entry_detach(b);
update:
 if(blc_cache.slot[b].id!=blc_cache.current)blc_cache.r[blc_cache.current].refs++;
 memset(&blc_cache.slot[b],0,16);
 blc_cache.slot[b].ptr=p;
 blc_cache.slot[b].id=blc_cache.current&255;
 if(flag)blc_entry_upload_palette(b,0,-1);
 return 1;
}