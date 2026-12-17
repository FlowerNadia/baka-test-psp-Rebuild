typedef struct { void *buf; s32 buf_size; u8 pad8[24]; } FrameInfo;
typedef struct { void *data; s32 len; } SjChunk;
typedef struct SjUni SjUni;
typedef struct { void *pad[8]; void (*put_chunk)(SjUni*,s32,SjChunk*); } SjVtbl;
struct SjUni { SjVtbl *vtbl; };
typedef struct { u8 pad0[0x38]; s32 width,height,num_frames; u8 pad44[8]; s32 limit; u32 fmt,pos; s32 used; u8 pad5C[0x24]; u8 mpeg[0x248]; s32 pool_num,pool_info_size; FrameInfo *pool_info; s32 unk2D4; SjUni *img_pool_sj; void *sj_work; s32 sj_work_size,unk2E4,unk2E8,unk2EC,unk2F0; } Movie;
extern char D_089508AC[],D_089508C0[],D_089508D0[],D_08950A38[],D_08951110[],D_08951144[],D_0895117C[],D_089511B0[];
extern s32 movie_allocation_span(Movie*,s32,u32,char*) __attribute__((const));
extern void movie_report_error(char*,...);
extern void memset(void*,s32,s32);
extern SjUni *sjuni_create(s32,void*,s32);
extern s32 sceMpegAvcQueryYCbCrSize(void*,s32,s32,s32,s32*);
extern s32 sceMpegAvcInitYCbCr(void*,s32,s32,s32,void*);
static void my_malloc(Movie*p,void**out,s32 size,u32 align,char*name) {
u32 ptr; s32 n=movie_allocation_span(p,size,align,name); p->used+=n;
if(p->used>p->limit){movie_report_error(D_08950A38,name);ptr=0;}
else {ptr=((p->pos+align-1)/align)*align;p->pos+=n;} *out=(void*)ptr;
}
static s32 get_bpp(u32 fmt){switch(fmt){default:case 0:case 1:return 4;case 2:case 3:case 4:case 5:return 2;}}
static void query_size(s32 *out,void*m,s32 w,s32 h){sceMpegAvcQueryYCbCrSize(m,3,w,h,out);}
s32 movie_init_frame_pool(Movie*p){
s32 i,bpp,ret; s32 dummy[1];
p->pool_num=p->num_frames;p->pool_info_size=p->pool_num*sizeof(FrameInfo);
my_malloc(p,(void**)&p->pool_info,p->pool_info_size,8,D_089508AC);
memset(p->pool_info,0,p->pool_info_size);
bpp=get_bpp(p->fmt);
for(i=0;i<p->pool_num;i++){
if(p->fmt==5){
ret=sceMpegAvcQueryYCbCrSize(p->mpeg,1,p->width,p->height,&p->pool_info[i].buf_size);
if(ret!=0)movie_report_error(D_08951144,ret);
query_size(dummy,p->mpeg,p->width,p->height);
if((u32)(p->width*p->height*bpp)<(u32)p->pool_info[i].buf_size)movie_report_error(D_0895117C,p->pool_info[i].buf_size);
my_malloc(p,&((FrameInfo*)((u32)(i*32)+(u32)p->pool_info))->buf,p->pool_info[i].buf_size,16,D_089508C0);
ret=sceMpegAvcInitYCbCr(p->mpeg,1,p->width,p->height,p->pool_info[i].buf);
if(ret!=0)movie_report_error(D_089511B0,ret);
}else{p->pool_info[i].buf_size=p->width*p->height*bpp;my_malloc(p,&p->pool_info[i].buf,p->pool_info[i].buf_size,16,D_089508C0);}
}
p->sj_work_size=p->pool_num*16;my_malloc(p,&p->sj_work,p->sj_work_size,8,D_089508D0);
p->img_pool_sj=sjuni_create(0,p->sj_work,p->sj_work_size);
if(p->img_pool_sj==NULL){movie_report_error(D_08951110,0);return -1;}
for(i=0;i<p->pool_num;i++){SjChunk ck;ck.data=&p->pool_info[i];ck.len=sizeof(FrameInfo);p->img_pool_sj->vtbl->put_chunk(p->img_pool_sj,0,&ck);}
p->unk2F0=0xBBB;p->unk2EC=0;p->unk2D4=0;p->unk2E4=0;p->unk2E8=0;return 0;
}