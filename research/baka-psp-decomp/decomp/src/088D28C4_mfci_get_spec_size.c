extern void mfci_parse_memory_spec(void *, void *);
typedef struct { s8 active, flag; s16 pad; s32 block,size,count,a,b,c; char data[28]; } Slot;
extern Slot mfci_slots[40];
void mfci_countdown_noop(void) { s32 i=39; do {i-=20;}while(i>=0); }
s32 mfci_get_spec_size(void *p) { s32 v[4]; mfci_parse_memory_spec(p,v);return v[0]; }
Slot *mfci_find_free_slot(void) { Slot *p=mfci_slots,*r=0; s32 i; for(i=0;i<40;i++,p++){if(!p->active){r=p;break;}}return r; }
void mfci_init_slot_from_spec(Slot *p) {s32 v[4];s32 n;p->block=0x800;mfci_parse_memory_spec(p->data,v);n=p->block;p->size=v[0];p->active=1;p->a=0;p->c=0;p->b=0;p->flag=0;p->count=(v[0]+n-1)/n;}