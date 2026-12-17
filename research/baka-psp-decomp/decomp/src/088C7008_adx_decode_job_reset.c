void adx_decode_job_reset(volatile s32*p){p[11]=0;p[3]=0;p[10]=0;}
void acsfdr_set_end_callback(volatile s32*p,s32 a,s32 b,s32 c){p[16]=c;p[14]=a;p[15]=b;}