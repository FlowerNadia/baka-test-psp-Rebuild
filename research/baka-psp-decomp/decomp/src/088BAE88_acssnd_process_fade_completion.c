typedef struct Voice Voice; typedef struct VoiceMethods {void *pad[11];s32(*status)(Voice*);}VoiceMethods; struct Voice{VoiceMethods *vt;};
typedef struct Channel{void *x;s8 pending;u8 pad[3];void *handle;}Channel;
typedef struct SoundState{Voice *voices[6];Channel channels[12];s32 count;s8 active;u8 pad[0x33];void(*callback)(void*,s32);}SoundState;
extern s32 acsfdr_get_state(void*),acssnd_fades_complete(void*);extern void acsfdr_finish_fade(void*),acssnd_run_post_fade_action(void*,Channel*),acssnd_set_fading_flag(void*,s32);
void acssnd_process_fade_completion(SoundState*p){s32 i;Voice **v;s32 *row;void *h;Channel *c;if(p->active!=1)return;
i=0;if(p->count>0){s32 finished=3;v=p->voices;row=(s32*)p;do{h=(void*)row[8];c=(Channel*)(row+6);if((*v)->vt->status(*v)==finished)acsfdr_finish_fade(h);if(!acsfdr_get_state(h)&&((s8*)row)[28]){((s8*)row)[28]=0;acssnd_run_post_fade_action(p,c);}i++;v++;row+=3;}while(i<p->count);}
if(acssnd_fades_complete(p)==1){if(p->callback)p->callback(p,6);acssnd_set_fading_flag(p,0);}}