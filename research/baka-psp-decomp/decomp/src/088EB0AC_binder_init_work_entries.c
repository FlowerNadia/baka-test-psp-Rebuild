extern s32 cri_binder_next_bind_id,cri_binder_id_count;extern void*cri_binder_id_table;
static inline s32 *init_eb(u32 a){cri_binder_next_bind_id=1;a+=31;a=(a & ~31u);cri_binder_id_table=(void*)a;cri_binder_id_count=0;return (void*)a;}
static __attribute__((always_inline)) inline s32 *clear_words(s32*p,s32 n){if(n>0)do{--n;p[0]=0;p[1]=0;p+=2;}while(n);return p;}
void*binder_init_work_entries(u32 a,s32 n){return clear_words(init_eb(a),n);}
