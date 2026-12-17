typedef struct {s32 a,b,c,d,e;f32 f,g;s32 h,i,j;} TailC6;
typedef struct {u8 a,b,c,d,e,f;u16 g;u8 h,p[3];struct {u32 a,b,c,d;} blocks[64];u32 skipped;u8 i,q[3];TailC6 tail;} SubC6;
typedef struct {u8 a,b,c,d;u16 e;u8 f,g;u8 p[8];SubC6 sub[5];TailC6 tail;} RecC6;
typedef struct {u8 active,mode,p2,p3,type,count,ready,p7;u8 ids[24];s32 values[24];RecC6 rec[24];} ObjC6;
extern u8 D_000202A0[];
s32 board_route_chain_search(void*);s32 board_route_chain_first_direction(void*);s32 board_route_chain_get_distance(void*);
u8 board_neighbor_at(u8,s32);s32 board_direction_between_tiles(u8,s32);u8 board_cpu_trace_unbranched_destination(u8,s32,u8);s32 board_cpu_score_landing(void*,s32);s32 board_tile_count(void);
void board_player_reset(void*);void board_scored_path_construct(void);void board_scored_path_destroy(void);
void runtime_construct_array_without_cleanup(void*,s32,s32,void*);void runtime_destroy_array(void*,s32,s32,void*,s32,s32);
static __inline void copyC6_tmp(RecC6 *dd,RecC6 *ss){
s32 k;u32 n;
dd->a=ss->a;dd->b=ss->b;dd->c=ss->c;dd->d=ss->d;dd->e=ss->e;dd->f=ss->f;dd->g=ss->g;
for(k=0;k<8;k++)dd->p[k]=ss->p[k];
for(n=0;n<5;n++){SubC6 *d=&dd->sub[n],*s=&ss->sub[n];s32 j;
d->a=s->a;d->b=s->b;d->c=s->c;d->d=s->d;d->e=s->e;d->f=s->f;d->g=s->g;d->h=s->h;
for(j=0;j<3;j++)((SubC6*)((u32)j+(u32)d))->p[0]=s->p[j];
{s32 block=0;for(;block<64;block++){d->blocks[block]=s->blocks[block];}}
d->i=s->i;for(j=0;j<3;j++)((SubC6*)((u32)j+(u32)d))->q[0]=s->q[j];d->tail=s->tail;}
dd->tail=ss->tail;
}
static __inline void copyC6(RecC6 *dd,RecC6 *ss){
s32 k;u32 n;
dd->a=ss->a;dd->b=ss->b;dd->c=ss->c;dd->d=ss->d;dd->e=ss->e;dd->f=ss->f;dd->g=ss->g;
for(k=0;k<8;k++)((RecC6*)((u32)k+(u32)dd))->p[0]=ss->p[k];
for(n=0;n<5;n++){SubC6 *d=&dd->sub[n],*s=&ss->sub[n];s32 j;
d->a=s->a;d->b=s->b;d->c=s->c;d->d=s->d;d->e=s->e;d->f=s->f;d->g=s->g;d->h=s->h;
for(j=0;j<3;j++)((SubC6*)((u32)j+(u32)d))->p[0]=s->p[j];
{s32 block=0;for(;block<64;block++){d->blocks[block]=s->blocks[block];}}
d->i=s->i;for(j=0;j<3;j++)((SubC6*)((u32)j+(u32)d))->q[0]=s->q[j];d->tail=s->tail;}
dd->tail=ss->tail;
}
static __inline s8 finishC6(ObjC6 *o,RecC6 *tmp,s8 result){o->ready=result;runtime_destroy_array(tmp->sub,5,0x43c,board_scored_path_destroy,0,0);return result;}
s8 board_cpu_rank_routes(ObjC6 *o){
RecC6 tmp;s32 k,i,j,enumerate;
if(!o->active)return 0;
for(k=0;k<o->count;k++)if(!board_route_chain_search(&o->rec[k]))return 0;
runtime_construct_array_without_cleanup(tmp.sub,5,0x43c,board_scored_path_construct);
board_player_reset(&tmp.tail);
i=0;
if(i<o->count){
do {
 for(j=0;j<o->count-i-1;j++){
 s32 a,b;
 a=board_neighbor_at(o->mode,board_route_chain_first_direction(&o->rec[j]));
 a=board_direction_between_tiles(o->mode,a);
 a=board_cpu_trace_unbranched_destination(o->mode,a,o->type);
 a=board_cpu_score_landing((u8*)o+(u32)D_000202A0,a);
 a=board_route_chain_get_distance(&o->rec[j])-a;
 b=board_neighbor_at(o->mode,board_route_chain_first_direction(&o->rec[j+1]));
 b=board_direction_between_tiles(o->mode,b);
 b=board_cpu_trace_unbranched_destination(o->mode,b,o->type);
 b=board_cpu_score_landing((u8*)o+(u32)D_000202A0,b);
 if(board_route_chain_get_distance(&o->rec[j+1])-b<a){
 copyC6_tmp(&tmp,&o->rec[j+1]);
 copyC6(&o->rec[j+1],&o->rec[j]);
 copyC6(&o->rec[j],&tmp);
 }
 }
i++;
}while(i<o->count);
}
enumerate=0;
if(enumerate<o->count){
 do {
  ((ObjC6*)((u32)o+(u32)enumerate))->ids[0]=board_neighbor_at(o->mode,board_route_chain_first_direction(&o->rec[enumerate]));
  {s32 v=board_direction_between_tiles(o->mode,((ObjC6*)((u32)o+(u32)enumerate))->ids[0]);((ObjC6*)((u32)o+(u32)enumerate))->ids[0]=board_cpu_trace_unbranched_destination(o->mode,v,o->type);}
  o->values[enumerate]=0;
  {u8 id=((ObjC6*)((u32)o+(u32)enumerate))->ids[0];if(id<board_tile_count())o->values[enumerate]=board_cpu_score_landing((u8*)o+(u32)D_000202A0,((ObjC6*)((u32)o+(u32)enumerate))->ids[0]);}
  enumerate++;
 } while(enumerate<o->count);
}
return finishC6(o,&tmp,1);
}
