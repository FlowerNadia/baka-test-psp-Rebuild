extern char D_0894E01C[],D_0894E100[],D_08B23AC7[];
extern s32 adxstmf_is_open_ready(void*);extern void adx_report_error(char*);
s32 adxf_is_open_ready_internal(void**p){if(!p){adx_report_error(D_0894E01C);return 0;}return adxstmf_is_open_ready(p[1]);}
extern void adxf_wait_for_open(void*);extern s64 adxstmf_get_size_bytes64(void*);
s32 adxf_get_size_sectors_internal(s32*p){if(!p){adx_report_error(D_0894E100);return -3;}if(p[3]==0xfffff){adxf_wait_for_open(p);p[3]=(adxstmf_get_size_bytes64((void*)p[1])+2047)/2048;if(p[3]>0xffffe)return -1;}return p[3];}
s32 adx_parse_end_marker(u16*p,s32 n,s16*out){s32 r=-1;if(n>=16){u16 x=p[0];r=-2;if((u16)((x>>8)|(x<<8))==0x8001){s32 y=((s16*)p)[1];r=0;*out=(((y>>8)&255)|(y<<8))+4;}}return r;}
extern void adxf_enter(void),adxf_leave(void);
extern s32 adxf_begin_partition_load(s32,s32,s32,s32,s32,s32,s32,s32,void*,s32,s32);
s32 adxf_begin_nested_partition(s32 a,s32 b,s32 c,s32 d){s32 r;adxf_enter();r=adxf_begin_partition_load(a,b,c,0,0,0,0xfffff,d,(void*)((u32)D_08B23AC7&~31),2048,0);adxf_leave();return r;}