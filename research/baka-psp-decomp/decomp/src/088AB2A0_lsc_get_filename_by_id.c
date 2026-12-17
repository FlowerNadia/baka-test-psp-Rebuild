void lsc_entry_hook_noop(void);void lsc_exit_hook_noop(void);void lsc_report_error(char*,...);extern char D_0894B604[],D_0894B630[];
typedef struct {s32 id,value;u8 pad[24];} Entry;
typedef struct {u8 pad[0x38];Entry entries[16];} Stream;
s32 lsc_get_filename_by_id(Stream *p,s32 id){
s32 i,value;
lsc_entry_hook_noop();
if(p==0){lsc_report_error(D_0894B630);value=0;}
else{
i=0;do {
if(p->entries[i].id==id)break;i++;
if(p->entries[i].id==id)break;i++;
if(p->entries[i].id==id)break;i++;
if(p->entries[i].id==id)break;i++;
if(p->entries[i].id==id)break;i++;
if(p->entries[i].id==id)break;i++;
if(p->entries[i].id==id)break;i++;
if(p->entries[i].id==id)break;i++;
}while(i<16);
if(i==16){lsc_report_error(D_0894B604,id);value=0;}
else value=((Stream*)((u8*)p+(i<<5)))->entries[0].value;
}
lsc_exit_hook_noop();return value;
}