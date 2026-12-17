typedef struct {s32 state;u16 id;u8 pad[18];} Rec;
typedef struct {u16 index;u8 pad[14];} Link;
typedef struct {Rec rec[9];Link link[12];u8 pad[11];u8 flag;u8 tail[4];} Global;
extern Global blc_cache;
s32 blc_find_cached_id(u16 id){s32 i;for(i=0;i<9;i++){if(blc_cache.rec[i].id==id)return i;}return 65535;}
s32 blc_entry_busy(s32 n){u16 k=*(u16*)((char*)&blc_cache+((n&65535)*16)+216);if(k!=65535){if(*((u8*)&blc_cache+419)==0 && *(s32*)((char*)&blc_cache+k*24)==0)return 1;return 0;}return 1;}
s32 blc_find_free_slot(void){s32 i;for(i=0;i<9;i++){if(!blc_cache.flag){if(blc_cache.rec[i].state==0)return i;}else if(blc_cache.rec[i].id==65535)return i;}return 65535;}
typedef struct {u8 active,pad;s8 toggle,pad2;s16 cur,other,reset;} Item;
void toggle_state_flip(Item*p){s8 t;s16 v;if(p && p->active){p->active=0;p->reset=0;t=p->toggle;v=0;if(t==0)v=p->other;p->cur=v;p->toggle=(t==0);}}
