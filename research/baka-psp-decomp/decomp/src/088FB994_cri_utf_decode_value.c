typedef struct{u8 p[28];u8 *strings,*data;} DecodeCtx;
typedef struct{u8 type;u8 pad[7];union{u8 b;u16 h;u32 w;u64 q;u32 pair[2];u64 vector[2];f32 f;f64 d;}v;} DecodeValue;
#define BE32(p) (((u32)(p)[0]<<24)|((u32)(p)[1]<<16)|((u32)(p)[2]<<8)|(p)[3])
#define BE64(p) (((u64)(p)[0]<<56)|((u64)(p)[1]<<48)|((u64)(p)[2]<<40)|((u64)(p)[3]<<32)|((u64)(p)[4]<<24)|((u64)(p)[5]<<16)|((u64)(p)[6]<<8)|(u64)(p)[7])
void cri_utf_decode_value(DecodeCtx *ctx,u8 *p,u32 type,DecodeValue *out){
u32 offset;union{u32 i;f32 f;} word;union{u64 q;f64 d;} wide;
out->type=type;
switch(type){
case 0:case 1:out->v.b=p[0];return;
case 2:case 3:out->v.h=p[1]|(p[0]<<8);return;
case 4:case 5:out->v.w=BE32(p);return;
case 6:case 7:out->v.q=BE64(p);break;
case 8:word.i=BE32(p);out->v.f=word.f;return;
case 9:wide.q=BE64(p);out->v.d=wide.d;return;
case 10:offset=BE32(p);if(!offset){out->v.w=0;return;}out->v.w=(u32)(ctx->strings+offset);return;
case 11:out->v.pair[0]=(u32)(ctx->data+BE32(p));out->v.pair[1]=BE32(p+4);return;
case 12:out->v.vector[0]=BE64(p);out->v.vector[1]=BE64(p+8);return;
case 13:break;
default:return;
}}