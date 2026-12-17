extern void adxf_enter(void),adxf_leave(void),adx_report_error(char*);
extern char D_0894E3B8[],D_0894E38C[],D_0894E154[],D_0894E17C[],D_0894E1B0[];
typedef struct{u32 pad[5];s32 reqstart,req,read;} Adxf;
s32 adxf_get_read_sectors(Adxf*p){s32 r=-3;adxf_enter();if(p)r=p->read;else adx_report_error(D_0894E3B8);adxf_leave();return r;}
s32 adxf_get_requested_sectors(Adxf*p,s32*out){s32 r=-3;adxf_enter();if(p){*out=p->reqstart;r=p->req;}else{adx_report_error(D_0894E38C);*out=0;}adxf_leave();return r;}
typedef struct{u32 a,b;s32 count;} Partition;
extern Partition*D_08B23570[];
s32 adxf_validate_member_id(u32 id,s32 file){char*error=D_0894E154;Partition*p;if(id<256 && (p=D_08B23570[id])!=0){error=D_0894E17C;if(p->count>0){if(file>=0 && file<p->count)return 0;error=D_0894E1B0;}}adx_report_error(error);return -3;}
extern s32 adxf_resolve_member_info(s32,s32,s32,s32*,s32,s32,s32*);
s32 adxf_get_member_sector_range(s32 a,s32 b,s32 c,s32 d,s32 e){struct{s32 x,y;}v;s32 r;adxf_enter();r=adxf_resolve_member_info(a,b,c,&v.x,d,e,&v.y);adxf_leave();return r;}