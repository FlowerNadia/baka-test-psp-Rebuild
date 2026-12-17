typedef struct{char pad[0x804];s16 v;}Table;extern Table scenario_session;extern void sort_s16_with_ids(s16*,u8*,s32,s32);
void scenario_rank_first_nine_stats(s16*a,u8*b){s32 i=0;Table*q=&scenario_session;s16*p=a;do{u8*t=(u8*)(i+(u32)b);*p=q->v;*t=i;i++;q=(Table*)((char*)q+2);p++;}while(i<9);sort_s16_with_ids(a,b,9,3);}
extern u32 bit_index_of(void*);
void input_map_bind(void*p,s32 b,s32 c,s32 d){u32 i=bit_index_of(p);if(i<16){*(s32*)((char*)p+i*4+0x14)=d;*((u8*)p+i+4)=c;*(s32*)p|=b;}}
void input_map_clear(void*p){s32 i;char*q;*(s32*)p=0;i=0;q=p;do{char*t=(char*)p+i;*(s32*)(q+0x14)=0;*(volatile u8*)(t+4)=0;i++;q+=4;}while(i<16);}