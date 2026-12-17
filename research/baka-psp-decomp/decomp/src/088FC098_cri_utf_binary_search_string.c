static inline void* search_base(s64 p,s32 index){index *= 8; { s64 offset=index; return (void*)(s32)(p+offset); }}
extern u32 cri_utf_row_count(void*);
extern s32 cri_utf_get_string(void*,s32,s32);
extern s32 libc_compare_cstrings(s32,s32);
s32 cri_utf_binary_search_string(void *obj,s32 index,s32 key){
    s32 *table; s32 kind; u32 hi, lo=0, mid; s32 base;
    base = (s32)search_base((s32)obj, index);
    kind = *(s32*)((char*)base+0x38);
    table = *(s32**)((char*)base+0x3c);
    hi = cri_utf_row_count(obj);
    do {
        mid = (lo+hi-1)>>1;
        base = libc_compare_cstrings(cri_utf_get_string(obj, table[mid], kind), key);
        if (!base) return table[mid];
        if (base <= 0) lo = mid+1;
        else hi = mid;
    } while (lo != hi);
    return -1;
}
