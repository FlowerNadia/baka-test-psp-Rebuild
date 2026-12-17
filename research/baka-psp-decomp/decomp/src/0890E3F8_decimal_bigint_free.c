extern struct{u8 pad[0x44];u32 bits;void*ctx;} D_08AE9C40;
extern void gu_set_context_state(void*,s32,s32,void*);
void gu_disable_state(s32 a){gu_set_context_state(D_08AE9C40.ctx,a,0,D_08AE9C40.ctx);D_08AE9C40.bits&=~(1<<a);}
typedef struct Entry{struct Entry*next;s32 index,a,b,kind,value;} Entry;
extern Entry *decimal_bigint_alloc(void*,s32);
void decimal_bigint_from_word(void*p,s32 value){Entry*e=decimal_bigint_alloc(p,1);e->value=value;e->kind=1;}
typedef struct {u8 pad[0x4c];Entry **heads;} EntryTable;
void decimal_bigint_free(EntryTable*p,Entry*e){if(e){s32 n=e->index;e->next=p->heads[n];p->heads[n]=e;}}

s32 decimal_strip_trailing_zeros(u32 *arg0) {
    s32 var_2;
    s32 var_6;
    s32 var_6_2;
    s32 var_6_3;
    u32 var_5;

    var_5 = *arg0;
    if (var_5 & 7) {
        if (!(var_5 & 1)) {
            if (!(var_5 & 2)) {
                *arg0 = var_5 >> 2;
                return 2;
            }
            *arg0 = var_5 >> 1;
            return 1;
        }
        return 0;
    }
    var_2 = 0;
    if (!(var_5 & 0xFFFF)) {
        var_2 = 0x10;
        var_5 = var_5 >> 0x10;
    }
    var_6 = var_5 & 0xF;
    if (!(var_5 & 0xFF)) {
        var_2 += 8;
        var_5 = var_5 >> 8;
        var_6 = var_5 & 0xF;
    }
    var_6_2 = var_5 & 3;
    if (var_6 == 0) {
        var_2 += 4;
        var_5 = var_5 >> 4;
        var_6_2 = var_5 & 3;
    }
    var_6_3 = var_5 & 1;
    if (var_6_2 == 0) {
        var_2 += 2;
        var_5 = var_5 >> 2;
        var_6_3 = var_5 & 1;
    }
    if (var_6_3 == 0) {
        var_5 = var_5 >> 1;
        var_2 += 1;
        if (var_5 == 0) {
            return 0x20;
        }
    }
    *arg0 = var_5;
    return var_2;
}
