typedef struct {u8 pad[0x7d4];u16 values[16];s32 count;} StackState;
extern StackState scenario_session;
static inline void push(StackState *p,s32 a){a &=65535;if(p->count<16)p->values[p->count++]=a;}
void script_push_label(s32 a){push(&scenario_session,a);}
u16 script_pop_label(void){s32 n=scenario_session.count-1;u16 v;if(n<0)return 65535;scenario_session.count=n;v=scenario_session.values[n];scenario_session.values[scenario_session.count]=0;return v;}