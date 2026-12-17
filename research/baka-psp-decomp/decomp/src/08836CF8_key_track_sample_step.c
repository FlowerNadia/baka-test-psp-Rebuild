typedef struct {u32 time;f32 value;} Key;
typedef struct {u32 unk,start,duration; s32 mode,count;Key *keys;} Track;
extern s32 key_track_find_segment(Track*,u32,s32);
s32 key_track_sample_step(Track*p,f32*out,u32 t){u32 start=p->start,end=start+p->duration;if(p->mode==0){if(t>=end){*out=p->keys[p->count-1].value;return 1;}if(start<t){if(t-start-1>=end){*out=p->keys[p->count-1].value;return 1;}}}{s32 i=key_track_find_segment(p,t,0);*out=p->keys[i].value;}return 0;}