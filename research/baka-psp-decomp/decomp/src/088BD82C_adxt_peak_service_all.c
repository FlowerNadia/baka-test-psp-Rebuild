typedef struct {s8 active,state;char pad[46];} Entry;
extern Entry adxt_peak_pool[16];extern void adxt_peak_process_windows(Entry*);
void adxt_peak_service_all(void){int i=0;Entry*p=adxt_peak_pool;do{
if(p->active==1 && p->state==2)adxt_peak_process_windows(p);
Entry*q1=p+1;if(q1->active==1 && q1->state==2)adxt_peak_process_windows(q1);
Entry*q2=p+2;if(q2->active==1 && q2->state==2)adxt_peak_process_windows(q2);
Entry*q3=p+3;int again;
if(q3->active==1 && q3->state==2){i+=4;adxt_peak_process_windows(q3);again=i<16;}else{i+=4;again=i<16;}
p+=4;if(!again)break;
}while(1);}