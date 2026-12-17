extern struct{u8 pad[0x44];u32 bits;void*ctx;} D_08AE9C40;
extern void gu_set_context_state(void*,s32,s32,void*);
void gu_disable_state(s32 a){gu_set_context_state(D_08AE9C40.ctx,a,0,D_08AE9C40.ctx);D_08AE9C40.bits&=~(1<<a);}
typedef struct Entry{struct Entry*next;s32 index,a,b,kind,value;} Entry;
extern Entry *decimal_bigint_alloc(void*,s32);
void decimal_bigint_from_word(void*p,s32 value){Entry*e=decimal_bigint_alloc(p,1);e->value=value;e->kind=1;}
typedef struct {u8 pad[0x4c];Entry **heads;} EntryTable;
void decimal_bigint_free(EntryTable*p,Entry*e){if(e){s32 n=e->index;e->next=p->heads[n];p->heads[n]=e;}}

s32 decimal_strip_trailing_zeros(u32*p){u32 v=*p;s32 n;
if(v&7){if(v&1)return 0;if(v&2){*p=v>>1;return 1;}*p=v>>2;return 2;}
n=0;if(!(v&65535)){n=16;v>>=16;}if(!(v&255)){n+=8;v>>=8;}if(!(v&15)){n+=4;v>>=4;}if(!(v&3)){n+=2;v>>=2;}if(!(v&1)){v>>=1;n++;if(!v)return 32;}*p=v;return n;}