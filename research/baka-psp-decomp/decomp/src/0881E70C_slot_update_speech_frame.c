typedef struct {u32 lo,hi;} PairE70;
typedef struct {u8 a[0x2f];u8 state;u8 b[0x26];u8 current,previous;u8 c[0x18];PairE70 pair;u8 d[8];} ObjE70;
typedef struct {ObjE70 objects[7];u8 pad[0x3bc-0x380];s32 first,second;u8 extra[8];u8 flag;} GlobalE70;
extern GlobalE70 D_0896AC30;
extern u64 D_08935160;
extern s32 D_089587D8;
extern void (*D_0893C00C[])(s32,void*);
extern void audio_channel_get_time(s32,s32*,s32*);
extern s32 audio_channel_amplitude_ge_300(s32);
#define F(p,t,o) (*(t*)((u8*)(p)+(o)))
void slot_update_speech_frame(u8 index){
u32 base=(u32)&D_0896AC30; void*p=(void*)((index<<7)+base);u64 pair;
audio_channel_get_time(2,&D_0896AC30.first,&D_0896AC30.second);
if(D_0896AC30.second==1){
if(F(p,u8,0x2f)==255){
if(D_0896AC30.flag!=1){pair=D_08935160;F(p,u8,0x56)=0;F(p,u64,0x70)=pair;F(p,u8,0x57)=0;goto done;}
D_0893C00C[13](D_089587D8,(u8*)p+0x70);F(p,u8,0x57)=F(p,u8,0x72);
}else{F(p,u8,0x57)=F(p,u8,0x56);}
}else{
if(audio_channel_amplitude_ge_300(2)==0){pair=D_08935160;F(p,u8,0x56)=0;F(p,u64,0x70)=pair;F(p,u8,0x57)=0;goto done;}
D_0893C00C[13](D_089587D8,(u8*)p+0x70);F(p,u8,0x57)=F(p,u8,0x72);
}
done:;
}