typedef struct PQ5 PQ5;typedef struct PV5{u8 pad[24];void(*get)(PQ5*,s32,s32,void*);void(*put)(PQ5*,s32,void*);void(*use)(PQ5*,s32,void*);s32(*available)(PQ5*,s32);}PV5;
struct PQ5{PV5*v;};
typedef struct Ch5{PQ5*input[2];PQ5*output[2];s32 pos[2];}Ch5;
typedef struct Peak5{s32 unk0;Ch5 c;s32 channels,samples;f32 scale;s32 unk28;long processed;}Peak5;
typedef struct Packet5{void*data;s32 size,extra[2];}Packet5;
#define AB(v) ((v)<-(v)?-(v):(v))
#define MX(a) peak=(a)>peak?(a):peak
void adxt_peak_process_windows(Peak5*p){
 Packet5 in,out;
 s32 i,frames,n,chunk=(s32)((f32)p->samples*p->scale);
 for(i=0;i<p->channels;i++){
 Ch5 *c=&p->c;
 PQ5 **outs=c->output;
 s32 avail=c->input[i]->v->available(c->input[i],1)/2/chunk;
 s32 space=outs[i]->v->available(outs[i],0)/16;
 n=avail<space?avail:space;
 for(frames=0;frames<n;frames++){
 s32 peak=0,done=0;
 while(done<chunk){
 s32 count,k,v; s16*data;
 c->input[i]->v->get(c->input[i],1,(chunk-done)*2,&in);
 count=in.size/2;data=(s16*)in.data;
 if(count>0){s32 rem=(-count)&3;k=count;
if(rem){if(rem>=3)goto e3;if(rem>=2)goto e2;v=*data++;v=AB(v);MX(v);k--; e2:v=*data++;v=AB(v);MX(v);k--; e3:v=*data++;v=AB(v);MX(v);k--; if(k==0)goto sampled5;}
do{
v=data[0];v=AB(v);MX(v);
v=data[1];v=AB(v);MX(v);
v=data[2];v=AB(v);MX(v);
v=data[3];v=AB(v);MX(v);
k-=4;data+=4;
}while(k!=0);
} sampled5:;
 done+=count;
 c->input[i]->v->use(c->input[i],0,&in);
 }
 outs[i]->v->get(outs[i],0,16,&out);
 ((s32*)out.data)[0]=peak;
 ((s32*)out.data)[1]=c->pos[i];
 ((s32*)out.data)[2]=p->samples;
 ((s32*)out.data)[3]=chunk;
 outs[i]->v->use(outs[i],1,&out);
 c->pos[i]+=chunk;p->processed++;
 }
 }
}