typedef struct {s32 key,active,size,pad;} Entry;
typedef struct {Entry entry[128];s32 used,free,heap,total;} Table;
extern Table game_heap_tracker;extern u8 game_heap_tracking_initialized;
extern void game_heap_reset_slot(s32);extern s32 game_heap_query_free_bytes(void);extern void fpl_heap_free(s32,s32);
s32 game_heap_find_pointer(s32 key){s32 i=0;Entry *p=game_heap_tracker.entry;do{if(p->key==key)return i&65535;i++;p++;}while(i<128);return 65535;}
void game_heap_init_tracking(s32 a){s32 i;if(!game_heap_tracking_initialized){i=0;do{game_heap_reset_slot(i&255);i++;}while(i<128);game_heap_tracker.heap=a;game_heap_tracker.total=a;game_heap_tracker.used=0;game_heap_tracker.free=game_heap_query_free_bytes();game_heap_tracking_initialized=1;}}
void game_heap_free_tracked(s32 a){s32 i,n,used;if(a){i=game_heap_find_pointer(a);if(i!=65535){fpl_heap_free(game_heap_tracker.heap,a);used=game_heap_tracker.used;n=game_heap_tracker.entry[i].size;game_heap_tracker.used=used-n;game_heap_tracker.free+=n;game_heap_tracker.total-=n;game_heap_reset_slot(i&255);}}}
void game_heap_free_tag_one(void){s32 i=127;Entry*p=&game_heap_tracker.entry[127];do{if(p->active==1)game_heap_free_tracked(p->key);i--;p--;}while(i>=0);}