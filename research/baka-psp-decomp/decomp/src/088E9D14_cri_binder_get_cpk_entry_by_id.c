extern char D_089523D0[],D_089523DC[];extern s32 cri_binder_critical_section;
s32 cri_binder_lookup_id_internal(void*,u16,s32,s32,s32,s32*);
s32 cri_binder_lookup_cpk_entry_info(s32,s32,u16,void*);
void cri_cs_enter(s32);void cri_cs_leave(s32);void cri_report_error(s32,char*);void cri_report_error_code(s32,char*,s32);
s32 cri_binder_get_cpk_entry_by_id(void*a,u16 id,s32*out){s32 r=0,handle=0,t;
if((a==0)|(out==0)){cri_report_error_code(0,D_089523D0,-2);return -2;}
out[0]=0;out[1]=0;out[2]=0;out[3]=0;out[4]=0;out[5]=0;out[6]=0;out[7]=0;
r=cri_binder_lookup_id_internal(a,id,0,0,0,&handle);
if(r!=0)return r;
if(handle){cri_cs_enter(cri_binder_critical_section);r=cri_binder_lookup_cpk_entry_info(handle,0,id,out);cri_cs_leave(cri_binder_critical_section);}
else{cri_report_error(1,D_089523DC);return -1;}
return r;
}