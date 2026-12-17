typedef struct {s8 pad;s8 state;s8 pad2[2];void *handle;s32 unk8,fd,total,pos;void *buf;s32 progress,requested,mode;} FileReq;
extern char D_089516FC[],D_08951720[],D_08951744[];
extern s32 cri_loader_read_range(void*,s64,s64,void*,s64);
extern void cri_report_error(s32,char*);
extern void cri_report_error_code(FileReq*,char*,s32);
s32 crifs_read_sectors_async(FileReq*p,s32 count,void*out){
    s32 result;
    if(p){
        if(count<0){cri_report_error(0,D_089516FC);result=-1;goto done;}
        if(!out){cri_report_error(0,D_08951720);result=-1;goto done;}
        result=0;
        if(p->fd>=0){
            result=p->total-p->pos;if(result>count)result=count;
            if(result==0 || p->mode==1){
                p->state=1;p->requested=0;result=0;
            }else{
                s64 size=(s64)(result<<11);
                cri_loader_read_range(p->handle,(s64)(p->pos<<11),size,out,size);
                p->state=2;p->pos+=count;p->buf=out;p->requested=count;result=count;
            }
            p->progress=0;
        }
    }else{cri_report_error_code(p,D_08951744,-2);result=-1;}
done: return result;
}