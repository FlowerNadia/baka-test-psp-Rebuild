typedef union {s32 w[8];s64 q[4];} Record;
void cri_binder_apply_alternate_source(Record*a,Record*b){s32 t=a->w[0];if(t){b->w[0]=t;b->w[6]=a->w[1];b->q[1]=a->q[1];b->w[7]=a->w[4];}}