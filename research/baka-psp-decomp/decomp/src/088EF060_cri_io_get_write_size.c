typedef s64 alias64 __attribute__((may_alias));
s32 cri_io_get_write_size(s32*a,s32 b,alias64*c){s32 r; s32(*cb)(s32,alias64*);*c=-1;r=-1;cb=(s32(*)(s32,alias64*))a[13];if(cb)r=cb(b,c);return r;}