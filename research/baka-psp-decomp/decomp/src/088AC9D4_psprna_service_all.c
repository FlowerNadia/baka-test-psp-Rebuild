typedef struct {s8 state;char pad[55];} Slot;
extern Slot psprna_handles[16];
extern void psprna_increment_service_depth(void),psprna_decrement_service_depth(void);
extern void psprna_fill_silence(Slot*);
static inline void visit(Slot*p){if(p->state==1)psprna_fill_silence(p);}
void psprna_service_all(void) {s32 i;Slot *p;psprna_increment_service_depth();p=psprna_handles;for(i=0;i<16;i++,i+=7,p+=8){visit(p);visit(p+1);visit(p+2);visit(p+3);visit(p+4);visit(p+5);visit(p+6);visit(p+7);}psprna_decrement_service_depth();}