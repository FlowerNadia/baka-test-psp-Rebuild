typedef struct {s32 type,x[3];} IoKind;
s32 cri_psp_io_classify_path(void*,IoKind*);
s32 cri_psp_io_get_device_id(void*path,s32*out){IoKind kind;s32 v,r=cri_psp_io_classify_path(path,&kind);if(kind.type>=0){if(kind.type<3){*out=0;goto done;}v=1;if(kind.type!=3)goto bad;goto storeValue;}bad:v=-1;storeValue:*out=v;done:return r;}
typedef struct {s32(*open)(s32,s32*);s32(*close)(s32);s32(*read)(s32,s32);} IoCallbacks;
s32 cri_io_call_slot_2(IoCallbacks*p,s32 a,s32 b){s32 r=-1;s32(*cb)(s32,s32)=p->read;if(cb)r=cb(a,b);return r;}
s32 cri_io_call_slot_1(IoCallbacks*p,s32 a){s32 r=-1;s32(*cb)(s32)=p->close;if(cb)r=cb(a);return r;}
s32 cri_io_exists(IoCallbacks*p,s32 a,s32*out){s32 r=-1;s32(*cb)(s32,s32*);*out=0;cb=p->open;if(cb)r=cb(a,out);return r;}