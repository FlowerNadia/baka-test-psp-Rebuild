typedef struct {s32 type,x[3];} IoKind;extern s32 cri_psp_io_classify_path(void*,IoKind*);
s32 cri_psp_io_get_device_id(void*path,s32*out){IoKind kind;s32 r=cri_psp_io_classify_path(path,&kind);
switch(kind.type){case 0:case 1:case 2:*out=0;break;case 3:*out=1;break;default:*out=-1;break;}return r;}