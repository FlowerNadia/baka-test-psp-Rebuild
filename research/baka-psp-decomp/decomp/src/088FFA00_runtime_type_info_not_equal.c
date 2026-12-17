typedef struct {s32 a,b,value;} Item;
static inline s32 different(Item*p,Item*q){s32 a=p->value,b=q->value;return a!=b || !a;}
s32 runtime_type_info_not_equal(Item*a,Item*b){Item*p=a;s32 r=0;if(p!=b && different(p,b))r=1;return r&255;}