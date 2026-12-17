s32 cri_io_is_write_complete(s32*a,s32 b,s32*c){s32(*cb)(s32,s32*);s32 r=-1;*c=1;cb=(s32(*)(s32,s32*))a[11];if(cb)r=cb(b,c);return r;}
s32 cri_io_start_read(s32*a,s32 b,s64 c,s64 d,s32 e,s64 f){s32(*cb)(s32,s64,s64,s32,s64)=(void*)a[6];s32 r=-1;if(cb)r=cb(b,c,d,e,f);return r;}
s32 cri_io_get_size(u8*a,s32 b,s64*c){s32(*cb)(s32,s64*);s32 r=-1;*c=-1;cb=(void*)*(s32*)(a+0x14);if(cb)r=cb(b,c);return r;}
s32 cri_io_close(s32*a,s32 b){void(*cb)(s32)=(void*)a[4];s32 r=-1;if(cb){cb(b);r=0;}return r;}