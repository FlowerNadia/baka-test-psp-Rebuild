typedef struct { u8 pad[3]; u8 flag; s32 pad4[10]; s32 v2c,v30,v34,v38,v3c,v40,v44; u8 pad48[0x58]; s32 va0,va4,va8,vac; } ResetState;
void adxsjd_reset_counters(volatile ResetState *a) { a->v38=0x7fffffff; a->v3c=-1; a->vac=0; a->va0=0; a->v2c=0; a->v30=0; a->v34=0; a->v40=0; a->v44=0; a->flag=0; a->va8=0; }
