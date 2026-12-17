typedef union {s64 value; s32 words[2];} OutEEF;
s32 cri_io_get_read_size(s32*a,s32 b,OutEEF*c){s32 r;s32(*cb)(s32,OutEEF*);c->value=-1;r=-1;cb=(s32(*)(s32,OutEEF*))a[9];if(cb)r=cb(b,c);return r;}