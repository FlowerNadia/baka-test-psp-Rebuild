extern void adxstmf_enter_noop(void);extern void adxstmf_leave_noop(void);extern s32 cvfs_get_file_size(s32);
u64 adxstmf_get_path_size64(s32 a){s64 r;adxstmf_enter_noop();r=cvfs_get_file_size(a);adxstmf_leave_noop();return r;}
s32 adxstmf_get_path_size(s32 a){s32 r;adxstmf_enter_noop();r=cvfs_get_file_size(a);adxstmf_leave_noop();return r;}
void adxstmf_set_read_pause(s8 *a,s32 b){adxstmf_enter_noop();a[0x48]=b;adxstmf_leave_noop();}
s8 adxstmf_get_read_pause(s8 *a){s8 r;adxstmf_enter_noop();r=a[0x48];adxstmf_leave_noop();return r;}