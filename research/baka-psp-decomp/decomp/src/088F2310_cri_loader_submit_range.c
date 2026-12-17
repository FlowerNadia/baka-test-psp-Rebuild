extern s32 cri_loader_start_read(s32,s64,s32,s32,s32);extern void cri_report_error(s32,char*);extern char D_08953820[];
s32 cri_loader_submit_range(s32 a,s64 offset,s64 size,s32 buf,s64 size2){
if((size>0x7fffffffLL)|(size2>0x7fffffffLL)){cri_report_error(0,D_08953820);return -2;}
return cri_loader_start_read(a,offset,(s32)size,buf,(s32)size2);
}