extern void aixp_enter_noop(void),aixp_leave_noop(void),aixp_report_error(char*),adxt_SetKeyString(s32,s32);
extern char D_0894ED84[],D_0894EDAC[],D_0894EDD4[];
typedef struct {s8 pad[0x1b4];s8 flag,enabled;u8 pad1[6];s32 phrase;u8 pad2[0xd0];s32 a,b;} Phrase;
void aixp_set_next_phrase_callback(Phrase*p,s32 a,s32 b){aixp_enter_noop();p->enabled=1;p->a=a;p->b=b;p->flag=0;aixp_leave_noop();}
void aixp_set_phrase_prefetch_count(Phrase*p,s32 a){aixp_enter_noop();if(!p)aixp_report_error(D_0894ED84);else if(a<=0)aixp_report_error(D_0894EDAC);else p->phrase=a;aixp_leave_noop();}
void aixp_set_key_string(void*p,s32 a){s32*q,i=0;aixp_enter_noop();q=(s32*)((char*)p+16);if(*((s8*)p+3)>0)do{i++;adxt_SetKeyString(*q,a);q++;}while(i<*((s8*)p+3));aixp_leave_noop();}
s32 aixp_get_phrase_prefetch_count(Phrase*p){s32 r=-1;aixp_enter_noop();if(p)r=p->phrase;else aixp_report_error(D_0894EDD4);aixp_leave_noop();return r;}