extern void aixp_enter_noop(void),aixp_leave_noop(void),aixp_report_error(char*),adxt_SetKeyString(s32,s32);
extern char D_0894ED84[],D_0894EDAC[],D_0894EDD4[];
typedef struct {s8 pad[0x1b4];s8 flag,enabled;u8 pad1[6];s32 phrase;u8 pad2[0xd0];s32 a,b;} Phrase;
void aixp_set_key_string(void*p,s32 a){s32*q,i=0;aixp_enter_noop();if(*((s8*)p+3)>0){q=(s32*)((char*)p+16);do{i++;adxt_SetKeyString(*q,a);q++;}while(i<*((s8*)p+3));}aixp_leave_noop();}