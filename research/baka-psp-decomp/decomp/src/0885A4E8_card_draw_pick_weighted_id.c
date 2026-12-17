typedef struct{u8*cur,*first,*last;u8**node;}It;
typedef struct{It f,l;}Rg;
typedef struct{Rg rg;u8**map;s32 size;}Dq;
typedef struct{It a,b;u8 flag;}Pair;
typedef struct{s32 tag;Rg rg;}Rng;
typedef struct{u8 pad[0x58];s32 handle;}Sys;
typedef struct{void*f[5];void(*seed)(s32);void*cmp[14];s32(*get)(void);}FnTab;
extern void byte_deque_init_map(Dq*,s32);
extern void byte_deque_destroy(Dq*,s32);
extern void byte_deque_push_back_grow(Dq*,u8*);
extern void byte_deque_shuffle(It*,It*,void*);
extern void deque_byte_iter_offset(Dq*,It*,s32);
extern void libc_puts(const char*);
extern void libc_abort(void);
extern s32 board_round_event_is_enabled(s32);
extern u8 *board_get_card_record(s32);
extern Sys board_scene_state;
extern char D_0893EAB0[];
extern FnTab D_0893C00C;
static inline void cps(It *a,u32 s){a->cur=((It*)s)->cur;a->first=((It*)s)->first;a->last=((It*)s)->last;a->node=((It*)s)->node;}
static inline It *cp(It *a,void *b){u32 s=(u32)b; a->cur=((It*)s)->cur;a->first=((It*)s)->first;a->last=((It*)s)->last;a->node=((It*)s)->node;return a;}
static inline void cpd(It *a,It *b){a->cur=b->cur;a->first=b->first;a->last=b->last;a->node=b->node;}
static inline void destroy2(Rg *g){It f,l,c,e;Pair p;u32 sf,sc;It *ep;cpd(&f,&g->f);sf=(u32)&f;cpd(&l,&g->l);cps(&c,sf);sc=(u32)&c;ep=cp(&e,&l);cp(&p.a,(void*)sc);cp(&p.b,ep);p.flag=0;}
u8 card_draw_pick_weighted_id(u8 *arg0){
 Rng r; Dq d; u8 pushed; It out; u8 value; Dq*dp=&d; u8*pp; s32 j; Sys*sys; s32 five; s32 idx; s32 i; u8 v; u32 ra;
 d.rg.f.cur=0;d.rg.f.first=0;d.rg.f.last=0;d.rg.f.node=0;d.rg.l.cur=0;d.rg.l.first=0;d.rg.l.last=0;d.rg.l.node=0;
 d.map=0;d.size=0;
 byte_deque_init_map(dp,0);
 v=arg0[6];
 if(v!=0xFF){value=v;destroy2(&d.rg);byte_deque_destroy(dp,0);return value;}
 i=0;idx=0;five=0;sys=&board_scene_state;j=0;
 for(pp=&pushed,five=5;i<34;i++){idx=(u8)i;
  if(board_get_card_record(idx)[4]==five){if(board_round_event_is_enabled(sys->handle))continue;}
  for(j=0;j<board_get_card_record(idx)[5];j++){
   u8*e=d.rg.l.last;
   u8*p=d.rg.l.cur;
   pushed=i;
   if(p!=e-1){u8*t=p++;if(t){*t=pushed;p=d.rg.l.cur+1;}d.rg.l.cur=p;}else{byte_deque_push_back_grow(dp,pp);}}}
 D_0893C00C.seed(D_0893C00C.get());
 cpd(&r.rg.f,&d.rg.f);ra=(u32)&r.rg.f;cpd(&r.rg.l,&d.rg.l);
 byte_deque_shuffle((It*)ra,&r.rg.l,&D_0893C00C.cmp[0]);
 if((d.rg.l.node-d.rg.f.node)*128+(d.rg.l.cur-d.rg.l.first)+(d.rg.f.last-d.rg.f.cur)-128==0){libc_puts(D_0893EAB0);libc_abort();for(;;);}
 deque_byte_iter_offset(dp,&out,0);
 value=*out.cur;
 destroy2(&d.rg);byte_deque_destroy(dp,0);
 return value;
}
