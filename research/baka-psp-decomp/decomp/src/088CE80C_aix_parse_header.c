typedef struct AIXEntry{ s8 kind;u8 pad[3];s32 value; s32 spare[2];} AIXEntry;
typedef s32 AIXWord __attribute__((may_alias));
typedef struct AIXPhrase{AIXWord a,b,c,d;} AIXPhrase;
typedef u16 AIXHalf __attribute__((may_alias));
typedef struct AIXState{u8 major,minor;u16 pad2;s32 value;f32 rate;s8 streams;u8 padD[3];AIXEntry entries[32];s32 count,capacity;AIXPhrase*phrases;AIXPhrase local[4];s32 groups;u16 group[1][4];} AIXState;
extern char aix_header_trailer[],D_0894F0A4[];
extern s32 libc_cstring_length(char*);
extern s32 libc_memcmp(u8*,char*);
extern void aix_init_single_track_fallback(AIXState*);
extern void aixp_report_error(char*);
static inline s32 read32(u8 *q){return (q[0]<<24)|(q[1]<<16)|(q[2]<<8)|q[3];}
static inline s32 read16(u8 *q){return(q[0]<<8)|q[1];}
static inline s32 read16lo(u8 *q){return q[1]|(q[0]<<8);}
typedef struct {char pad[16];s32 value;} StreamValue;
static inline void streamword(u32 base,s32 i,s32 v){StreamValue *p=(StreamValue*)(u32)(i<<4);((StreamValue*)((char*)p+base))->value=v;}
s32 aix_parse_header(u8 *data,s32 size,AIXState*out){
 s32 copyrightLen=libc_cstring_length(aix_header_trailer),length,i;u8*p=data;
 if(size<0x1800)return -1;
 if(read32(data)!=0x41495846){aix_init_single_track_fallback(out);return 0;}
 p=data+4;length=read32(p);
 if(libc_memcmp(data+(length-copyrightLen)+8,aix_header_trailer))return -1;
 p=data+8;out->major=*p++;out->minor=*p++;out->rate=(f32)read16(p);p+=2;{s32 b=p[1],a=p[0],c=p[2],d=p[3];out->value=(a<<24)|(b<<16)|(c<<8)|d;}p+=4;
 p=data+24;if(out->capacity<4){out->capacity=4;out->phrases=out->local;}
 out->count=read16(p);p+=2;
 if(out->capacity<out->count){aixp_report_error(D_0894F0A4);return -2;}
 p=data+32;
 for(i=0;i<out->count;i++){out->phrases[i].a=read32(p);p+=4;out->phrases[i].b=read32(p);p+=4;out->phrases[i].c=read32(p);p+=4;out->phrases[i].d=read32(p);p+=4;}
 out->groups=*(s8*)p;p+=8;
 for(i=0;i<out->groups;i++){((AIXHalf*)((u32)out+i*8+0x260))[0]=read16lo(p);p+=2;((AIXHalf*)((u32)out+i*8+0x260))[1]=read16lo(p);p+=2;((AIXHalf*)((u32)out+i*8+0x260))[2]=read16lo(p);p+=2;((AIXHalf*)((u32)out+i*8+0x260))[3]=read16lo(p);p+=2;}
 out->streams=*(s8*)p;p+=8;
 for(i=0;i<out->streams;i++){streamword((u32)out+4,i,read32(p));p+=4;*(s8*)((u32)out+16+i*16)=*p;p+=4;}
 return length+8;
}