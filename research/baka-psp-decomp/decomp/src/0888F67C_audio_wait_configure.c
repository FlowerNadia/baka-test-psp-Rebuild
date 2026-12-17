typedef struct{s32 a;u16 b,c;}Cfg;extern Cfg audio_wait_state;void audio_wait_configure(s32 a,u16 b,u16 c){audio_wait_state.a=a;audio_wait_state.b=b;audio_wait_state.c=c;}
typedef struct{char pad[0x804];s16 v;}Table;extern Table scenario_session;extern void sort_s16_with_ids(s16*,u8*,s32,s32);
void scenario_rank_first_nine_stats(s16*a,u8*b){s16*p=a;Table*q=&scenario_session;s32 i=0;do{*p=q->v;*(i+b)=i;i++;q=(Table*)((char*)q+2);p++;}while(i<9);sort_s16_with_ids(a,b,9,3);}
typedef struct{s32 mask;u8 kind[16];s32 value[16];}Slots;extern u32 bit_index_of(Slots*);
void input_map_bind(Slots*p,s32 b,s8 c,s32 d){u32 i=bit_index_of(p);if(i<16){p->value[i]=d;p->kind[i]=c;p->mask|=b;}}
void input_map_clear(Slots*p){s32 i;Slots*q;p->mask=0;i=0;q=p;do{char*t=(char*)p+i;q->value[0]=0;t[4]=0;i++;q=(Slots*)((char*)q+4);}while(i<16);}