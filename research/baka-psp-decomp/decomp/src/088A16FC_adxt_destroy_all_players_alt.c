/* identical to adxt_destroy_all_players (matched), with its names changed by decompdecomp */
typedef struct { s8 state; u8 rest[195]; } Item15;
extern Item15 adxt_handle_pool[16];
extern void adx_enter_noop(void),adx_leave_noop(void);
extern void adxt_Destroy(Item15 *);
void adxt_destroy_all_players_alt(void) { Item15 *p; adx_enter_noop(); p=adxt_handle_pool; do { if(p[0].state==1) adxt_Destroy(p+0);
{ Item15 *q1=p+1; if(q1->state==1) adxt_Destroy(q1); }
{ Item15 *q2=p+2; if(q2->state==1) adxt_Destroy(q2); }
{ Item15 *q3=p+3; if(q3->state==1) adxt_Destroy(q3); }
{ Item15 *q4=p+4; if(q4->state==1) adxt_Destroy(q4); }
{ Item15 *q5=p+5; if(q5->state==1) adxt_Destroy(q5); }
{ Item15 *q6=p+6; if(q6->state==1) adxt_Destroy(q6); }
{ Item15 *q7=p+7; if(q7->state==1) adxt_Destroy(q7); } p+=8; } while((s32)p<(s32)(adxt_handle_pool+16)); adx_leave_noop(); }