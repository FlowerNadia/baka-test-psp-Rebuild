typedef struct {void *data; s32 size; s32 a,b;} AudioBuf;
typedef struct AudioObj AudioObj;
typedef struct {void (*pad[6])(void); void (*read)(AudioObj*,s32,s32,AudioBuf*); void (*giveback)(AudioObj*,s32,AudioBuf*); void (*consume)(AudioObj*,s32,AudioBuf*);} AudioVT;
struct AudioObj{AudioVT *vt;};
typedef struct {s8 active,flag,unk,channel,index;u8 pad5;u16 volume,pan;u8 padA[2];AudioObj *left,*right;u8 pad14[16]; void (*callback)(void*); void *userdata;u8 pad2c[0x1054];void* buffers[2];} AudioState;
extern u32 sceKernelGetSystemTimeLow(void);
extern void sceKernelDelayThread(s32);
extern s32 sceAudioOutput2OutputBlocking(s32,void*);
extern s32 audio_output_panned_blocking(s32,u32,u32,void*);
extern void pspmout_interleave_stereo_pcm16(void*,void*,void*,s32);
extern u32 D_08AE5790,D_08AE578C;
extern volatile u32 D_08AE5794;
extern s32 D_08AE5788;
extern s32 (*pspmout_pcm_callback)(void*,s32);
void pspmout_submit_stereo_block(AudioState *p){
AudioBuf l,r;
u32 t0,t1,t2;
s32 result;
t0=sceKernelGetSystemTimeLow();
if(p->callback)p->callback(p->userdata);
t1=sceKernelGetSystemTimeLow();
D_08AE5790+=t1-t0;
p->left->vt->read(p->left,1,512,&l);
p->right->vt->read(p->right,1,512,&r);
if(l.size==512 && r.size==512){
pspmout_interleave_stereo_pcm16(p->buffers[p->index],l.data,r.data,16);
t2=sceKernelGetSystemTimeLow();
D_08AE5794+=t2-t1;
if(pspmout_pcm_callback==NULL){
if(!D_08AE5788)result=audio_output_panned_blocking(p->channel,p->volume,p->pan,p->buffers[p->index]);
else result=sceAudioOutput2OutputBlocking(32768,p->buffers[p->index]);
if(result<0)return;
if(p->flag!=1)return;
}else{
if(pspmout_pcm_callback(p->buffers[p->index],1024)<0)return;
}
D_08AE578C++;
p->left->vt->consume(p->left,0,&l);
p->right->vt->consume(p->right,0,&r);
if(++p->index==2)p->index=0;
}else{
p->left->vt->giveback(p->left,1,&l);
p->right->vt->giveback(p->right,1,&r);
sceKernelDelayThread(100);
}
}
