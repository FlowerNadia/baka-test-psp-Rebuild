typedef struct {u8 pad[0x20];s32 (*cb20)(s32);} CB20;
s32 cri_io_call_read_slot_8(CB20 *a,s32 b){s32 r=-1; s32 (*cb)(s32)=a->cb20;if(cb)r=cb(b);return r;}
s32 cri_io_is_read_complete(s32 *a,s32 b,s32 *c){s32 r=-1; s32 (*cb)(s32,s32*);*c=1;cb=(s32 (*)(s32,s32*))a[7];if(cb)r=cb(b,c);return r;}
s32 cri_io_get_write_size(s32 *a,s32 b,s32 *c){s32 r; s32 (*cb)(s32,s32*); c[0]=-1;c[1]=-1; r=-1;cb=(s32 (*)(s32,s32*))a[13];if(cb)r=cb(b,c);return r;}
s32 cri_io_get_read_size(s32 *a,s32 b,s32 *c){s32 r; s32 (*cb)(s32,s32*); c[0]=-1;c[1]=-1; r=-1;cb=(s32 (*)(s32,s32*))a[9];if(cb)r=cb(b,c);return r;}