typedef struct {s32 type,x[3];} IoKind;
s32 cri_psp_io_classify_path(void*,IoKind*);s32 cri_native_io_getstat(void*,void*);
s32 cri_psp_io_exists(void *path,s32 *out){
u8 stat[96];IoKind kind;s32 r;
if(cri_psp_io_classify_path(path,&kind)){*out=0;return -1;}
if(kind.type==-1){*out=0;return -1;}
r=cri_native_io_getstat(path,stat);
if(r){*out=0;if(kind.type==2)return r==(s32)0x80010002 ? -11 : 0;return 0;}
*out=1;return 0;}