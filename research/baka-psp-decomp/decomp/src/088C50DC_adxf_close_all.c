typedef struct { s8 state; u8 rest[51]; } Item50;
extern Item50 D_08B23230[16];
extern void adxf_enter(void),adxf_leave(void);
extern void adxf_close_internal(Item50 *);
void adxf_close_all(void) { Item50 *p; adxf_enter(); p=D_08B23230; do { if(p[0].state==1) adxf_close_internal(p);
{ Item50 *q1=p+1; if(q1->state==1) adxf_close_internal(q1); }
{ Item50 *q2=p+2; if(q2->state==1) adxf_close_internal(q2); }
{ Item50 *q3=p+3; if(q3->state==1) adxf_close_internal(q3); }
{ Item50 *q4=p+4; if(q4->state==1) adxf_close_internal(q4); }
{ Item50 *q5=p+5; if(q5->state==1) adxf_close_internal(q5); }
{ Item50 *q6=p+6; if(q6->state==1) adxf_close_internal(q6); }
{ Item50 *q7=p+7; if(q7->state==1) adxf_close_internal(q7); }
p+=8; } while((s32)p<(s32)(D_08B23230+16)); adxf_leave(); }