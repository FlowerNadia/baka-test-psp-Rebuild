typedef struct {s8 unk0,mode;u8 p2[6];void*stream;void*voice;u8 p10[416];s32 active;s8 loopRange,playing,unk1b6,loopAll;u8 p1b8[8];s32 frame;u8 p1c4[4];s32 first,last;u8 p1d0[192];s32(*callback)(void*,s32,s32);void*user;} PlayerA8;
s32 aix_demux_get_phrase_count(void*);s32 aix_demux_get_passthrough_mode(void*);void aix_demux_get_phrase_byte_range(void*,s32,s32*,s32*);void aix_demux_signal_end(void*);
void aixp_lock(void);void aixp_unlock(void);
void adxstmf_set_sector_position(void*,s32);void adxstmf_set_boundary_sector(void*,s32);void adxstmf_start_read(void*);
void aixp_advance_phrase(PlayerA8*p){s32 out[2],frame,status;
if(p->active==1||p->mode==2){
if(p->callback){s32 end=aix_demux_get_phrase_count(p->stream);p->frame=p->callback(p->user,p->frame,end-1);if(p->frame<0){p->loopRange=0;p->playing=0;p->loopAll=0;}}
else p->frame++;
if(p->loopAll==1){if(p->frame>=aix_demux_get_phrase_count(p->stream))p->frame=0;}
else if(p->loopRange==1){if(p->frame>=p->last)p->frame=p->first;}
if(p->playing==1){if(p->frame<aix_demux_get_phrase_count(p->stream)){
aixp_lock();frame=p->frame;status=aix_demux_get_passthrough_mode(p->stream);
if(status==0){aix_demux_get_phrase_byte_range(p->stream,frame,&out[0],&out[1]);adxstmf_set_sector_position(p->voice,out[0]/2048);adxstmf_set_boundary_sector(p->voice,(out[0]+out[1])/2048);adxstmf_start_read(p->voice);}
else if(status==1){adxstmf_set_sector_position(p->voice,0);adxstmf_set_boundary_sector(p->voice,-1);adxstmf_start_read(p->voice);}
aixp_unlock();return;}}
aix_demux_signal_end(p->stream);
}}