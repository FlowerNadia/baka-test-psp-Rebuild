typedef struct { u8 pad[0x14]; u8 selected[3],count; u16 sum; u8 rest[0x804-0x1A]; s16 weights[9]; } Ranking;
extern Ranking scenario_session;
extern void *memset(void*,s32,u32);
extern void sort_s16_with_ids(s16*,u8*,u8,s32);
void scenario_store_three_ranked_stats(void) {
s16 values[12];u8 ids[12];u16 sum=0;s32 count;s32 i;
memset(scenario_session.selected,0,4);
memset(values,0,24);memset(ids,0,12);
i=0;count=0;for(;i<9;i++){ values[count]=scenario_session.weights[i];ids[count]=i;count++; }
sort_s16_with_ids(values,ids,count,3);
if(count<3) {for(i=0;i<3;i++){if(i<count){u8 id=ids[i];scenario_session.selected[i]=id;sum+=scenario_session.weights[id];}else scenario_session.selected[i]=255;}}
else {for(i=0;i<3;i++){u8 id=ids[i];scenario_session.selected[i]=id;sum+=scenario_session.weights[id];}count=3;}
scenario_session.count=count;scenario_session.sum=sum;
}