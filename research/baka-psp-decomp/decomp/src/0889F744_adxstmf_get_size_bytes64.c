extern void adxstmf_enter_noop(void); extern void adxstmf_leave_noop(void); extern s32 cvfs_file_exists(s32); extern s32 cvfs_get_file_size(s32);
s32 adxstmf_path_exists(s32 a){s32 r;adxstmf_enter_noop();r=cvfs_file_exists(a);adxstmf_leave_noop();return r;}
s32 adxstmf_get_size_sectors(s32 *a){s32 r;adxstmf_enter_noop();r=*(volatile s32 *)&a[6];adxstmf_leave_noop();return r;}
s64 adxstmf_get_path_size64(s32 a){s32 r;adxstmf_enter_noop();r=cvfs_get_file_size(a);adxstmf_leave_noop();return r;}
s64 adxstmf_get_size_bytes64(s64 *a){s64 r;adxstmf_enter_noop();r=*(volatile s64 *)&a[2];adxstmf_leave_noop();return r;}