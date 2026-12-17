typedef struct {s32 a,b,c,state,e,error,pad[8],srcsize,pad3[2],offset,decoded,capacity;void *src;} Dec;
extern void crilayla_get_output_size(void*,s32,s32*);
extern s64 crilayla_decompress(s32,void*,s64,void*,s64);
extern void cri_report_error(s32,char*);
extern char D_08953D1C[],D_08953D4C[],D_08953D88[];
s32 decode_compressed_data_step(Dec*p){s32 size,r;
crilayla_get_output_size(p->src,p->srcsize,&size);
if(size<=0){cri_report_error(0,D_08953D1C);p->state=7;p->error=6;}
else if(p->capacity<size){cri_report_error(0,D_08953D4C);p->state=7;p->error=6;}
else {r=crilayla_decompress(p->c,p->src,(s64)p->offset,p->src,(s64)size);
if(r!=size){cri_report_error(0,D_08953D88);p->state=7;p->error=6;}
else{p->decoded=r;p->state=6;}}
return 0;}