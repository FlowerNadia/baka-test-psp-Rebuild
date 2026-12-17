typedef struct {s32 v[8];} Info;
typedef struct {s8 pad[2];s8 a,b;s32 c,d;s16 e,f;s32 g,h,i,j;s8 rest[28];s8 type;s8 end[3];} Hdr;
extern char D_0894FDB8[],D_0894FDEC[],D_0894FE28[];
extern void adx_report_error(char *);
extern void *memset(void *,s32,s32);
extern s32 adx_parse_header(void *,s32,s32 *,Hdr *);
static inline void clear_hdr(Hdr *h){memset(h,0,64);}
static inline s32 parse_hdr(void*p,s32 n,Hdr*h,s32*x){return adx_parse_header(p,n,x,h);}
void adx_get_stream_info(void *p,s32 n,Info *out){
 Info info; Hdr hdr; s32 x; s32 r;
 if(!p || !out){adx_report_error(D_0894FDB8);return;}
 info.v[0]=0;info.v[1]=0;info.v[2]=0;info.v[3]=0;info.v[4]=0;info.v[5]=0;info.v[6]=0;info.v[7]=0;
 clear_hdr(&hdr);
 r=parse_hdr(p,n,&hdr,&x);
 if(r==-4){adx_report_error(D_0894FDEC);return;}
 if(r<0){adx_report_error(D_0894FE28);return;}
 if(hdr.type==6) info.v[0]=2; else info.v[0]=1;
 info.v[1]=hdr.c;info.v[2]=hdr.b;info.v[3]=hdr.a;info.v[4]=hdr.d;info.v[5]=hdr.f;info.v[6]=hdr.h;info.v[7]=hdr.j;
 *out=info;
}
