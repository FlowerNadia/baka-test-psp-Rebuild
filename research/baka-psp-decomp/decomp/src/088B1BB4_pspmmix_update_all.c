typedef struct{ s8 state,active; s16 pad;s32 count; s32 slots[32];s32 pad88[2];s32 levels[32][2];} Slots;
void pspmmix_remove_input(Slots*p,u32 i){if(p&&i<32){p->slots[i]=0;p->count--;}}
void pspmmix_set_input_gain(Slots*p,u32 i,u32 j,s32 v){if(p&&i<32&&j<2){s32 t=v<255?v:255;p->levels[i][j]=t>0?t:0;}}
extern void memset(void*,s32,s32);
void pspmmix_destroy(Slots*p){if(p){if(p->active)p->active=0;p->state=0;memset(p,0,0x198);}}
extern Slots pspmmix_instance;extern void pspmmix_mix_output_block(Slots*);
static inline void update(Slots*p){if(p&&p->active==1)pspmmix_mix_output_block(p);}
void pspmmix_update_all(void){if(pspmmix_instance.state==1)update(&pspmmix_instance);}