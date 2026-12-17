extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void);extern s32 cvfs_get_status(void*);
s32 adxstmf_get_size_bytes(s32*p){s32 r;adxstmf_enter_noop();r=p[4];adxstmf_leave_noop();return r;}
s32 adxstmf_set_max_read_sectors(s32*p,s32 v){adxstmf_enter_noop();p[12]=v;adxstmf_leave_noop();return 1;}
s32 adxstmf_set_refill_limits(s32*p,s32 a,s32 b){adxstmf_enter_noop();p[8]=a;p[7]=b;adxstmf_leave_noop();return 1;}
void adxstmf_query_cvfs_status(void**p,s32*r){*r=cvfs_get_status(p[2]);}