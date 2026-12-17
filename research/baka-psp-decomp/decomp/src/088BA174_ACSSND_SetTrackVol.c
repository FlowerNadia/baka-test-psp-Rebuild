typedef struct Obj Obj;
typedef struct VT {u8 pad[56];void (*set)(Obj*,s32,s32);} VT;
struct Obj{VT *vt;};
typedef struct Entry{Obj *obj;u32 p[2];} Entry;
typedef struct State{u8 p0[24];Entry entries[1];u8 p24[52];s32 init;u8 p5c[12];s32 mode;u8 p6c[32];s32 tracks;u8 p90[12];s32 ready;u8 pa0[8];s32 count;s8 flag;u8 padad[23];s32 base;s32 *vol;} State;
extern char D_0894CC3C[];extern void acs_report_error(char*);
void ACSSND_SetTrackVol(State *s,s32 track,s32 vol){
s32 i;Entry *p;
if(!s->init){acs_report_error(D_0894CC3C);return;}
if(s->ready){if(track>=0){if(track<s->tracks){if(s->vol){
s->vol[track]=vol;
if(s->flag==1 && s->mode!=1)return;
i=0;if(s->count>0){p=s->entries;do{p->obj->vt->set(p->obj,track,s->base+vol);p++;i++;}while(i<s->count);}
}}}}}