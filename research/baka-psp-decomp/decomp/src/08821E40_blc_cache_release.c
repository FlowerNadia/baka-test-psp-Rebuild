typedef struct {s32 handle;u16 id,flag;s32 a,b,c,d;} Entry24;
typedef struct {u16 id,pad;s32 value,a,b;} Entry16;
typedef struct {Entry24 entries[9];Entry16 other[12];s32 extra1,extra2;u8 tail[8];} State424;
extern State424 blc_cache;
extern struct {s32 a,b,c;void(*destroy)(s32);s32 rest[6];} game_heap_api;
void blc_cache_release(void){s32 i=0;u16 invalid=65535;Entry24*p=blc_cache.entries;do{if(p->handle){game_heap_api.destroy(p->handle);p->handle=0;}p->id=invalid;p->flag=0;p->a=0;p->b=0;p->c=0;i++;p++;}while(i<9);for(i=0;i<12;i++){blc_cache.other[i].id=invalid;blc_cache.other[i].value=0;}if(blc_cache.extra1){game_heap_api.destroy(blc_cache.extra1);blc_cache.extra1=0;}if(blc_cache.extra2){game_heap_api.destroy(blc_cache.extra2);blc_cache.extra2=0;}}