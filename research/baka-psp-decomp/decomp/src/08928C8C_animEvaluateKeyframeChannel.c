typedef struct {u8 pad[0x40];f32 fraction;s32 a,b,c,d;} AnimState;
typedef struct {u16 id,flags;} AnimChannel;
extern void gim_anim_apply_channel(AnimState *,s32,f32);
extern f32 D_08957074;
void animEvaluateKeyframeChannel(AnimState *out,AnimChannel *channel,s16 *p,f32 t){
f32 frac=0.0f;s32 index,start,end,n,id,mode;
if(t<0.0f)t=0.0f;
index=(s32)t;
for(;;){n=*p++;if(n==0){end=*p;start=end;break;}
if(n>0){if(index<n){start=p[0];end=p[2];frac=t/(f32)n;break;}p++;}
else{n=-n;if(index<n){frac=t-(f32)index;start=p[index];index++;index=((index^n)==0)?n+1:index;end=p[index];break;}p+=n;}
index-=n;t-=(f32)n;}
s32 duration=n;id=channel->id;n=channel->flags;mode=n&15;
if((n&128)&&((id==3)|(id==11))){
if((mode==1)&(start!=end)){
f32 value=(f32)(end-start)*frac+(f32)start;s32 v;
if(value>=0.0f){if(duration){v=(s32)value;}else{v=(s32)value;}}
else{v=(s32)(value+D_08957074)-0x800000;}
if(start<end){start=v;end=v+1;frac=value-(f32)v;}
else{start=v+1;end=v;frac=(f32)start-value;}}
out->fraction=frac;
if(id==3){out->a=start;out->b=end;}else{out->c=start;out->d=end;}
}else{f32 value=(f32)start;if(mode==1)value+=(f32)(end-start)*frac;gim_anim_apply_channel(out,id,value);}
}