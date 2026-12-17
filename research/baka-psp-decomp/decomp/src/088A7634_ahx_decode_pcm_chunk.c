typedef struct StreamChunk {void *data;s32 size;s32 u8,uC;} StreamChunk;
typedef struct Stream Stream;typedef struct StreamOps {void *p0[6];void (*acquire)(Stream*,s32,s32,StreamChunk*);void(*release)(Stream*,s32,StreamChunk*);void(*commit)(Stream*,s32,StreamChunk*);s32(*available)(Stream*,s32);} StreamOps;
struct Stream {StreamOps *ops;};
typedef struct DecodeState {void *decoder;void *format;u8 pad8;u8 state;u8 padA[10];Stream *stream;s32 a18,a1C; s32 f20,f24,f28,f2C,f30,f34,f38,f3C,f40,f44,f48;void(*done)(void*);void*doneUser;void(*callback)(void*,s32,void*,s32);void*callbackUser;} DecodeState;
extern s32 ahx_stream_get_block_samples(DecodeState*),ahx_stream_get_pcm_bits(DecodeState*);
extern s32 ahx_frame_is_complete(void*),ahx_begin_frame(void*),ahx_get_total_samples(void*),ahx_bitreader_tell(void*);
extern s32 ahx_decode_pcm_block(void*,void*,s32,s32);
extern void ahx_stream_split_pcm_chunk(StreamChunk*,s32,StreamChunk*,StreamChunk*);void ahx_decode_pcm_chunk(DecodeState*p){
 void *d=p->decoder; Stream **stream=&p->stream;s32 samples=ahx_stream_get_block_samples(p);s32 bytes=ahx_stream_get_pcm_bits(p)/8;
 StreamChunk chunk,remain;s32 decoded,skip,total,status;
 if((*stream)->ops->available(*stream,0)/bytes<samples)return;
 if(ahx_frame_is_complete(d)){status=ahx_begin_frame(d);if(status==1){if(!p->f38)p->state=3;else{p->f20=0;p->f2C+=p->f28;p->f28=0;}return;}if(status==-1)return;}
 (*stream)->ops->acquire(*stream,0,samples*bytes,&chunk);
 if(chunk.size/bytes!=samples){(*stream)->ops->release(*stream,0,&chunk);return;}
 decoded=ahx_decode_pcm_block(d,chunk.data,0,samples);
 skip=p->f20<480?0:decoded;
 total=ahx_get_total_samples(p->decoder);
 if(total<skip+p->f28)skip=total-p->f28;
 ahx_stream_split_pcm_chunk(&chunk,skip*bytes,&chunk,&remain);
 if(p->callback && skip>0)p->callback(p->callbackUser,0,chunk.data,chunk.size);
 (*stream)->ops->commit(*stream,1,&chunk);
 (*stream)->ops->release(*stream,0,&remain);
 p->f20+=decoded;
 p->f24=(ahx_bitreader_tell(p->format)+7)/8;
 p->f28+=skip;p->f30+=decoded;p->f40+=decoded;
 if(p->f3C>=0 && p->f40>=p->f3C){if(p->done)p->done(p->doneUser);}
 if(!p->f38 && p->f28>=total)p->state=3;
}