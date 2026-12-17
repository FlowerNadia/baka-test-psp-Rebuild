typedef struct {u32 p0[2]; u32 *cur; u32 end; u8 p10[8]; u32 flags; u8 p1c[0x68]; u32 *weights; s32 count; f32 value;} GeWeights;
extern GeWeights gmo_command_context;
extern f32 D_08956F38;
void gmo_emit_morph_weights(void) {
 s32 n,i; u32 cmd,*out,*p,**cursor; f32 value,v; union { f32 f;u32 u;} bits;
 if((gmo_command_context.flags&0x40000) && gmo_command_context.count>0) {
 n=gmo_command_context.count; if(n>8)n=8;
 cursor=&gmo_command_context.cur;
 if(gmo_command_context.end<(u32)(gmo_command_context.cur+9)){gmo_command_context.end=0;return;}
 *gmo_command_context.cur++=0xff000000;
 if(gmo_command_context.weights) {
 if(n>0){s32 remaining; u32 command;out=gmo_command_context.cur;
 p=gmo_command_context.weights;
 remaining=n;command=0x2c000000;
 do {*out++=command|(*p++>>8);command+=0x1000000;}while(--remaining!=0);
 *cursor=out;}
 }else{
 value=gmo_command_context.value;
 i=0;if(n>0){u32 **dst=cursor;cmd=0x2c000000;do{
 v=1.0f-__builtin_fabsf(value-(f32)i);
 v = v<=0.0f ? 0.0f : v;
 bits.f=v;
 *(*dst)++=cmd|(bits.u>>8);
 cmd+=0x1000000;i++;
 }while(i<n); }
 }
 }
}