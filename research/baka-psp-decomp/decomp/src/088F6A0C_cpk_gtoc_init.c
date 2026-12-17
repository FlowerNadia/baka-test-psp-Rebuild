extern s32 cri_read_job_default_chunk_size;
s32 cri_read_job_get_default_chunk_size(void){return cri_read_job_default_chunk_size;}
void cpk_gtoc_init(volatile s32*p){p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;*(volatile s16*)((char*)p+0x28)=0;}
void cpk_gtoc_init_alignment_override(s32*p){p[2]=-1;}
void cri_utf_close(s32);
void cpk_close_gtoc(s32*p){if(p[3]){cri_utf_close(p[3]);p[3]=0;}if(p[2]){cri_utf_close(p[2]);p[2]=0;}if(p[1]){cri_utf_close(p[1]);p[1]=0;}}