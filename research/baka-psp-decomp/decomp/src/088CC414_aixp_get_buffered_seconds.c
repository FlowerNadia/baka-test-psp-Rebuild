extern void aixp_enter_noop(void),aixp_leave_noop(void),aixp_report_error(char*);
extern char D_0894EA20[],D_0894EA48[],D_0894EA70[];
void aixp_set_phrase_loop(void*p,s32 a){aixp_enter_noop();if(p)*((s8*)p+0x1b4)=a;else aixp_report_error(D_0894EA20);aixp_leave_noop();}
void aixp_set_phrase_advance(void*p,s32 a){aixp_enter_noop();if(p)*((s8*)p+0x1b5)=a;else aixp_report_error(D_0894EA48);aixp_leave_noop();}
void aixp_set_start_phrase(void*p,s32 a){aixp_enter_noop();if(p){*(s32*)((s8*)p+0x1c4)=a;*(s32*)((s8*)p+0x284)=0;*(s32*)((s8*)p+0x288)=0;}else aixp_report_error(D_0894EA70);aixp_leave_noop();}
typedef struct Obj3 Obj3; typedef struct {void*pad[9];s32(*get)(Obj3*,s32);} VT3;
struct Obj3{VT3*v;};
extern s32 AIXP_GetByteRate(void*);

static inline f32 ratio3(void*p){s32 n;Obj3*q;volatile f32 r;volatile f32 t=0;n=AIXP_GetByteRate(p);if(!n || __builtin_expect(!(q=*(Obj3**)((s8*)p+0x94)),1)){r=0;return r;}t=(f32)q->v->get(q,1)/(f32)n;r=t;return r;}
f32 aixp_get_buffered_seconds(void*p){volatile f32 r;aixp_enter_noop();r=ratio3(p);aixp_leave_noop();return r;}