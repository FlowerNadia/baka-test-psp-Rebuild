typedef struct { char pad[0x38]; s32 (*cb38)(s32); s32 (*cb3C)(s32); s32 (*cb40)(s32,s32*); } Callbacks;
s32 cri_mem_io_exists(void *arg0, s32 *arg1) { *arg1=1; return 0; }
s32 cri_io_call_slot_16(s32 *arg0,s32 arg1,s32 *arg2) { s32 (*cb)(s32,s32*); s32 result=-1; *arg2=0; cb=(s32 (*)(s32,s32*))arg0[16]; if(cb) result=cb(arg1,arg2); return result; }
s32 cri_io_call_slot_15(Callbacks *arg0,s32 arg1) { s32 (*cb)(s32); s32 result=-1; cb=arg0->cb3C; if(cb) result=cb(arg1); return result; }
s32 cri_io_call_slot_14(Callbacks *arg0,s32 arg1) { s32 (*cb)(s32); s32 result=-1; cb=arg0->cb38; if(cb) result=cb(arg1); return result; }