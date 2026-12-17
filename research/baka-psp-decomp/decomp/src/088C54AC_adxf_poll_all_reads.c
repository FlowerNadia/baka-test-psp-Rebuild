typedef struct { s8 state; u8 rest[51]; } Item54;
extern Item54 D_08B23230[16];
extern void adxf_enter(void),adx_lock_type_1(void),adx_unlock_type_1(void),adxf_leave(void);
extern void adxf_poll_read(Item54*);
void adxf_poll_all_reads(void) { Item54 *p; adxf_enter();adx_lock_type_1();p=D_08B23230;do {
{Item54 *q0=p+0;if(q0->state==1)adxf_poll_read(q0);}
{Item54 *q1=p+1;if(q1->state==1)adxf_poll_read(q1);}
{Item54 *q2=p+2;if(q2->state==1)adxf_poll_read(q2);}
{Item54 *q3=p+3;if(q3->state==1)adxf_poll_read(q3);}
{Item54 *q4=p+4;if(q4->state==1)adxf_poll_read(q4);}
{Item54 *q5=p+5;if(q5->state==1)adxf_poll_read(q5);}
{Item54 *q6=p+6;if(q6->state==1)adxf_poll_read(q6);}
{Item54 *q7=p+7;if(q7->state==1)adxf_poll_read(q7);}
p+=8;}while((s32)p<(s32)(D_08B23230+16));adx_unlock_type_1();adxf_leave();}