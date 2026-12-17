typedef struct {s32 id;u8 pad[20];s32 value; s32 tail;} Stream;
typedef struct {u8 pad[56];Stream streams[16];} Streams;
extern void lsc_entry_hook_noop(void),lsc_exit_hook_noop(void);
extern void lsc_report_error(char*,...);
extern char D_0894B65C[],D_0894B688[];
s32 lsc_get_status_by_id(Streams *p,s32 id){
s32 i,result;u8 *q;
lsc_entry_hook_noop();
i=0;q=(u8*)p+56;
if(!p){lsc_report_error(D_0894B688);result=-1;goto done;}
{
for(;i<16;) {if(*(s32*)q==id)break;q+=32;i++;
if(*(s32*)q==id)break;q+=32;i++;
if(*(s32*)q==id)break;q+=32;i++;
if(*(s32*)q==id)break;q+=32;i++;
if(*(s32*)q==id)break;q+=32;i++;
if(*(s32*)q==id)break;q+=32;i++;
if(*(s32*)q==id)break;q+=32;i++;
if(*(s32*)q==id)break;q+=32;i++;}
if(i==16){lsc_report_error(D_0894B65C,id);result=-1;}
else result=*(s32 *)((u8*)p+(i<<5)+80);
}
done:lsc_exit_hook_noop();return result;
}