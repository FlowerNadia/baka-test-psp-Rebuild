typedef struct {s32 a,b,c,d,e;f32 f,g;s32 h,i,j;} R50;
typedef struct {s32 a,b;f32 c,d;} E50;
typedef struct {E50 entries[65];R50 r;} O50;
extern void board_tile_scores_clear(O50*);extern s32 board_tile_count(void);
extern s32 board_tile_cost_per_level(O50*,u8),board_cpu_score_landing(R50*,u8);
extern f32 board_tile_inverse_cost_rank(O50*,u8),board_tile_price_rank(O50*,u8);
void board_tile_scores_build(O50*p,R50*r){s32 n,i;E50*q;
board_tile_scores_clear(p);p->r=*r;n=board_tile_count();
for(i=0,q=p->entries;i<n;i++,q++)q->b=board_tile_cost_per_level(p,(u8)i);
for(i=0,q=p->entries;i<n;i++,q++)q->c=board_tile_inverse_cost_rank(p,(u8)i);
for(i=0,q=p->entries;i<n;i++,q++)q->d=board_tile_price_rank(p,(u8)i);
for(i=0,q=p->entries;i<n;i++,q++)q->a=board_cpu_score_landing(r,(u8)i);
}