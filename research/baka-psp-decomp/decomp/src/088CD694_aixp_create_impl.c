typedef struct {s32 channels,streams,mode;} AudioParams;
typedef struct {s8 used,unk1,streams,channels; s32 unk4;void *codec,*decoder;u8 pad10[0x80];void *alloc;s32 unk94;void *handles[32];s32 buffer,size,extra,buffers[32];s32 block,align,unk1ac,unk1b0;s8 flags[4];s32 v1b8,v1bc,v1c0,v1c4,v1c8,v1cc;s32 tail;u8 pad1d4[0x18];s32 v1ec;u8 pad1f0[0x84];s32 mode;u8 pad278[8];s32 v280,v284,v288,v28c,v290,v294;} AudioSlot;
extern AudioSlot aixp_players[4];
extern char D_0894EFDC[];
extern void memset(void*,s32,s32);
extern s32 aixp_prepare_track_handles(void*,void*,s32,s32,s32);
extern void *sjrbf_create(void*,s32,s32);
extern void *aix_demux_create(s32,s32,void*);
extern void aix_demux_set_seek_callback(void*,void*,void*);
extern void *adxstmf_create(void*,s32);
extern void adxstmf_set_boundary_callback(void*,void*,void*);
extern void aixp_destroy_impl(void*);
extern void aixp_report_error(char*);
extern void aixp_apply_phrase_seek(void),aixp_advance_phrase(void);
#define W(p,o) (*(s32*)((u8*)(p)+(o)))
#define B(p,o) (*(s8*)((u8*)(p)+(o)))
static inline s32 slot_work_size(AudioParams *params){if(params->mode==1)return params->channels*0x4100;return (params->streams*0x40c0+0x40)*params->channels;}
void *aixp_create_impl(AudioParams *params,void *buffer,s32 size,s32 arg3,s32 arg4) {
 u8 *cur=(u8*)buffer+63;
 s32 left,n,i,index,block,extra,tmp,rounded,total,channels;u8 *arr1,*arr2;
 AudioSlot *p,*base;
 cur=(u8*)__builtin_allegrex_ins((u32)cur,0,0,6);
 left=size-(cur-(u8*)buffer);
 if(!buffer){aixp_report_error(D_0894EFDC);return 0;}
 index=0;base=aixp_players;
 if(base[0].used){index=1;if(base[1].used){index=2;if(base[2].used){index=3;if(base[3].used)index=4;}}}
 if(index==4)return 0;
 p=(AudioSlot*)(index*0x298+(u32)base);
 memset(p,0,0x298);
 p->channels=(u8)params->channels;
 p->streams=(u8)params->streams;
 p->mode=params->mode;
 p->block=0x2000;
 p->align=0x40;
 n=slot_work_size(params);
 if(aixp_prepare_track_handles(p,cur,n,arg3,arg4)<0)goto fail;
 if(!arg4){left-=n;cur+=n;if(left<0)goto fail;}
 i=0;channels=p->channels;
 if(channels>0){arr1=(u8*)p+4;arr2=(u8*)p+8;
 for(;i<p->channels;i++){
  block=p->block;extra=p->align;
  left-=block+extra;
  W(arr1+i*4,0x120)=(s32)cur;
  cur+=block+extra;
  if(left<0)goto fail;
  W(arr2+i*4,0x90)=(s32)sjrbf_create((void*)W(arr1+i*4,0x120),block,extra);
  if(!W(arr2+i*4,0x90))goto fail;
 }
 }
 tmp=left-0x2100;total=tmp>>31;rounded=tmp+((u32)total>>21);
 rounded=__builtin_allegrex_ins(rounded,0,0,11);
 total=rounded+0x2000;
 left-=total;
 p->buffer=(s32)cur;cur+=total;
 p->extra=0x2000;p->size=rounded;
 if(left<0)goto fail;
 p->tail=(s32)cur;
 if(left<0x100)goto fail;
 p->unk94=0;
 p->alloc=sjrbf_create((void*)p->buffer,rounded,0x2000);
 if(!p->alloc)goto fail;
 p->codec=aix_demux_create(params->channels,p->unk94,(u8*)p+0x98);
 if(!p->codec)goto fail;
 aix_demux_set_seek_callback(p->codec,aixp_apply_phrase_seek,p);
 p->decoder=adxstmf_create(p->alloc,0);
 if(!p->decoder)goto fail;
 adxstmf_set_boundary_callback(p->decoder,aixp_advance_phrase,p);
 p->unk1ac=0;
 p->flags[0]=0;p->flags[1]=1;p->flags[3]=0;
 p->v1b8=0;p->v1c4=0;p->v1bc=1;p->v1c0=0;p->v1c8=0;p->v1cc=1;
 p->v1ec=0;
 p->v290=0;p->v294=0;p->v280=0;p->v284=0;p->v288=0;
 p->used=1;
 return p;
 fail:aixp_destroy_impl(p);return 0;
}