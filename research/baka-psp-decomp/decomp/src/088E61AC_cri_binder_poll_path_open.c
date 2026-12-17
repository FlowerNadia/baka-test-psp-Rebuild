void cri_loader_get_status(s32,s32*);void cri_loader_get_io_handle(s32,s32*);void cri_loader_get_error_code(s32,s32*);void cri_loader_destroy(s32);
s32 cri_binder_poll_path_open(s32 a,s32*b,s32*c){
struct {s32 status,value,error;} v;s32 result;
*c=0;v.value=0;v.error=0;cri_loader_get_status(a,&v.status);
switch(v.status){case 2:cri_loader_get_io_handle(a,&v.value);break;case 3:cri_loader_get_error_code(a,&v.error);break;default:return 1;}
*b=v.value;cri_loader_destroy(a);
if(v.value!=0)return 2; if(v.error==-11)*c=3;else *c=2;return 3;
}