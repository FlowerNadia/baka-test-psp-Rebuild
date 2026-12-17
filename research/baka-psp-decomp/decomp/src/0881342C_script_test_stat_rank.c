s32 script_valid_stat_index(s32,s32);
s32 script_stat_is_nonzero(s32);
void sort_s16_with_ids(void*,void*,s32,s32);
void memset(void*,s32,s32);
typedef struct {u8 pad[0x804]; s16 v[9];} Stats;
extern Stats scenario_session;
u8 script_test_stat_rank(u16 mode,u16 id,u16 rank,s16 minimum) {
 s16 values[12]; u8 ids[12]; s32 r=rank, who; s32 i,n; Stats *p; s16 *out;
 id &= 0xFFF; who=id&255;
 if(script_valid_stat_index(who,id) && mode<3 && r<5) {
 memset(values,0,24); memset(ids,255,12);
 i=0;n=0;p=&scenario_session;
 do {
 if(mode==0 || (mode==1 && script_stat_is_nonzero((u16)i)) || (mode==2 && !script_stat_is_nonzero((u16)i))) {
 s16 v=p->v[0];
 if(v>=minimum) {values[n]=v;ids[n]=i;n++;}
 }
 i++;p=(Stats*)((s16*)p+1);
 }while(i<9);
 if(n) {
 sort_s16_with_ids(values,ids,(u8)n,3);
 if(r==4) {if(who==ids[n-1]) return 1;}
 else {if(who==ids[r]) return 1;}
 }
 }
 return 0;
}