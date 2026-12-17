typedef struct {u8 pad[3];s8 type;s32 a,b;u8 gap[0x18];s32 c,d,e,f,g,h;u8 r;s8 version;u8 tail[2];} Header;
typedef struct {s32 active,type,a,b,pad[3],c,d,e,f,g,h;union {u32 words[2];u16 halves[4];} key;} Info;
typedef struct {u8 pad[0x1b0];void *stream;u8 gap[0x34];Info info;u8 tail[0x800];u32 key[2];} Obj8;
extern u8 ahx_header_scratch[512];extern s32 D_08AE5B60;extern char D_0894E728[];
extern void *memset(void*,s32,s32);extern s32 ahx_bitreader_read(void*,s32),adx_parse_header(void*,s32,s32*,Header*);extern void ahx_derive_key_words(void*,s32,u16*,u16*,u16*);
void ahx_read_stream_header(Obj8 *p){
Header h;s32 size;s32 *sizep;u8 *cur,*end;Info *out=&p->info;void *stream=p->stream;
if(!stream)return;
memset(&h,0,64);size=0;
cur=ahx_header_scratch;end=cur+4;
while(cur!=end)*cur++=ahx_bitreader_read(stream,8);
sizep=&size;adx_parse_header(ahx_header_scratch,4,sizep,0);
end+=size;
while(cur!=end)*cur++=ahx_bitreader_read(stream,8);
if(adx_parse_header(ahx_header_scratch,512,sizep,&h)<0)return;
out->type=h.type;out->a=h.a;out->b=h.b;out->c=h.c;out->d=h.d;out->e=h.e;out->f=h.f;out->g=h.g;out->h=h.h;out->active=1;
if(h.version>=16){
out->key.halves[0]=0;if(!D_08AE5B60)D_08AE5B60=1;
ahx_derive_key_words(D_0894E728,6,&out->key.halves[1],&out->key.halves[2],&out->key.halves[3]);
}else if(h.version>=8){out->key.words[0]=p->key[0];out->key.words[1]=p->key[1];}
else{out->key.words[0]=0;out->key.words[1]=0;}
}