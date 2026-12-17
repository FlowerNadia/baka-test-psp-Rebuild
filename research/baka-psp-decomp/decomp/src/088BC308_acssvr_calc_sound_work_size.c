typedef struct {s32 channels,factor,rate,frames,blocks,x14,stereo,stream,extra,mode;} AudioConfig;
static inline s32 align_audio(s32 v){v+=2048;v+=((u32)(v>>31)>>21);v=__builtin_allegrex_ins(v,0,0,11);return v;}
s32 acssvr_calc_sound_work_size(s32 unused,AudioConfig *p){
s32 size,total,result;
if(p->stream){
if(p->mode)size=(align_audio(((p->rate/1000*25000)/44)*(p->channels+1))+0x40e4)*p->frames+80;
else size=(align_audio(((p->factor*(p->rate/1000)*25000)/44)*(p->channels+1))+p->factor*0x40c0+36)*p->frames+80;
}else{
if(p->mode)size=(align_audio(((p->rate/1000*25000)/44)*(p->channels+1))+36)*p->blocks+0x410c;
else size=(align_audio(((p->factor*(p->rate/1000)*25000)/44)*(p->channels+1))+36)*p->blocks+p->factor*0x40c0+76;
}
total=p->extra;total=total?size+0x1800:size;total+=68;
if(p->stereo)total*=2;
result=total+0x1e4;
if(p->stream)result+=p->frames*4;
return result;
}