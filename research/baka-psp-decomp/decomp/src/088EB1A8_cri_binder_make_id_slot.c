typedef struct EntryB {s32 a,b;} EntryB;
extern EntryB *cri_binder_id_table;extern s32 cri_binder_id_count;
EntryB *cri_binder_make_id_slot(s32 idx){
    EntryB*p=cri_binder_id_table+cri_binder_id_count;
    s32 count=cri_binder_id_count-idx;
    s32 tmp,rem;
    if(count<=0)return p;
    rem=(-count)&3;
    tmp=count+((rem>>2)-1);
    if(__builtin_expect(tmp>0,0))goto dispatch;
one:*p=p[-1];p--;count--;if(count<=0)return p;
loop:do{*p=p[-1];p--;*p=p[-1];p--;*p=p[-1];p--;*p=p[-1];p--;count-=4;}while(count>0);return p;
dispatch:if(!rem)goto loop;if(__builtin_expect(rem>=3,0))goto one;if(rem<2){*p=p[-1];p--;count=tmp;goto two;}
two:*p=p[-1];p--;count--;goto one;
}
