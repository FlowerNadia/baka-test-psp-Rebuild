typedef struct {
    s32 active;
    s32 state;
    u8 pad[60];
} Rcv;

extern Rcv rcv_converter_pool[32];
extern char D_0894F6D8[];
extern void rcv_convert_sj_loop(Rcv *);
extern void rcv_report_error(char *);

static inline void exec_rcv(Rcv *q) {
    if (!q) {
        rcv_report_error(D_0894F6D8);
    } else if (((volatile Rcv *)q)->state == 1) {
        rcv_convert_sj_loop(q);
    }
}

void rcv_service_all(void){s32 i;for(i=0;i<32;i++){Rcv*p=&rcv_converter_pool[i];if(p->active==1&&p->state==1)exec_rcv(p);}}