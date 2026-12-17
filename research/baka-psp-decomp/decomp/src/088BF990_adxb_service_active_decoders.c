typedef struct { s16 state; u8 pad[242]; } Record5;
extern Record5 adxb_decoder_pool[16];
extern void adxb_service_active_decoders(void){Record5 *p=adxb_decoder_pool;do{
 if(p[0].state==1)adxb_step_decode_dispatch(p);
{Record5 *q=p+1;if(q->state==1)adxb_step_decode_dispatch(q);}
{Record5 *q=p+2;if(q->state==1)adxb_step_decode_dispatch(q);}
{Record5 *q=p+3;if(q->state==1)adxb_step_decode_dispatch(q);}
{Record5 *q=p+4;if(q->state==1)adxb_step_decode_dispatch(q);}
{Record5 *q=p+5;if(q->state==1)adxb_step_decode_dispatch(q);}
{Record5 *q=p+6;if(q->state==1)adxb_step_decode_dispatch(q);}
{Record5 *q=p+7;if(q->state==1)adxb_step_decode_dispatch(q);}
p+=8;}while((s32)p<(s32)(adxb_decoder_pool+16));
}