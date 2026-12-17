typedef struct {s32 unknown;char*name;u32 checksum;s32 c,d,sectors,active,reset;} Entry8;
typedef struct {u8 pad0[2];u8 active;u8 pad1[17];s32 arg14,arg18;u32 pad1c;s32 index,count;void*handle;s32 sectors;u32 pad30[2];Entry8 entries[1];} Obj8;
extern void adxstmf_stop_async(void*),adxstmf_close_async(void*),adxstmf_start_read(void*);
extern u32 libc_cstring_length(char*);
extern void lsc_report_error(char*,...);
extern void adxstmf_open_range_async(void*,char*,s32,s32,s64);
extern void adxstmf_set_boundary_sector(void*,s32),adxstmf_set_refill_limits(void*,s32,s32),adxstmf_set_sector_position(void*,s32);
extern char D_0894B8C0[];
void lsc_start_head_stream(Obj8 *a){
 Obj8 *base=(Obj8*)((u8*)a+a->index*32); Entry8 *p=&base->entries[0];char *name;u32 len,sum,i;
 if(a->count<=0)return;
 adxstmf_stop_async(a->handle);adxstmf_close_async(a->handle);
 name=base->entries[0].name;len=libc_cstring_length(name);
 sum=0;
 i=0;
for(;i<len;i++)sum+=(u8)name[i];

 if(sum!=p->checksum){lsc_report_error(D_0894B8C0,p->name);return;}
 adxstmf_open_range_async(a->handle,p->name,p->c,p->d,(s64)p->sectors*2048);
 adxstmf_set_boundary_sector(a->handle,p->sectors);
 a->sectors=p->sectors;p->reset=0;a->active=0;
 adxstmf_set_refill_limits(a->handle,a->arg14,a->arg18);
 adxstmf_set_sector_position(a->handle,0);adxstmf_start_read(a->handle);
 a->active=1;p->active=1;
}
