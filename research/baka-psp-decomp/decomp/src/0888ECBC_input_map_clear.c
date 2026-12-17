typedef struct{s32 mask;u8 kind[16];s32 value[16];}Slots;extern u32 bit_index_of(Slots*,s32);
void input_map_bind(Slots*p,s32 b,s32 c,s32 d){u32 i=bit_index_of(p,b);if(i<16){p->value[i]=d;p->kind[i]=c;p->mask|=b;}}
typedef struct{s32 mask;u8 kind;}Byte;
void input_map_clear(Slots*p){s32 i;Slots*q;p->mask=0;i=0;q=p;do{volatile Byte*t=(Byte*)((char*)p+i);q->value[0]=0;t->kind=0;i++;q=(Slots*)((char*)q+4);}while(i<16);}