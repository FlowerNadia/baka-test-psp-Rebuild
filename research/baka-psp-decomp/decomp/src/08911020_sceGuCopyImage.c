typedef struct {u32 a,b;u32 *commands;} GuContext;extern GuContext *D_08AE9C88;
static inline void emit(GuContext *ctx,u32 cmd,u32 val){u32*p=ctx->commands;*p++=(cmd<<24)|val;ctx->commands=p;}
static inline void emit_word(GuContext *ctx,u32 w){u32*p=ctx->commands;*p++=w;ctx->commands=p;}
static inline u32 make_hi(u32 cmd,u32 addr){return(cmd<<24)|(((addr>>24)&15)<<16);}
void sceGuCopyImage(s32 psm,s32 sx,s32 sy,s32 width,s32 height,s32 srcw,u32 src,s32 dx,s32 dy,s32 dstw,void *dst){
GuContext*ctx=D_08AE9C88;u32 bound=(sx+width)|(dx+width);bound &=~1023u;if(bound!=0)return;
emit_word(ctx,make_hi(0xB3,src)|srcw);src &=0xffffff;emit(ctx,0xB2,src);emit(ctx,0xEB,(sy<<10)|sx);
emit_word(ctx,make_hi(0xB5,(u32)dst)|dstw);dst=(void*)((u32)dst&0xffffff);emit(ctx,0xB4,(u32)dst);emit(ctx,0xEC,(dy<<10)|dx);
emit(ctx,0xEE,((height-1)<<10)|(width-1));emit(ctx,0xEA,(psm==3)?1:0);}