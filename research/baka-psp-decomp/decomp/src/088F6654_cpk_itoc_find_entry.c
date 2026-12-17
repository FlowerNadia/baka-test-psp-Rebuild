typedef struct{void*a,*b;s32 ca,cb;u16 id;} Pair;
typedef struct{u16 id;u16 pad;s32 a,b,padC;s64 value;s32 flags;} Info;
s32 cpk_itoc_search_id(void*,u16,s32);s64 cpk_itoc_compute_offset(Pair*,s32,s32,u16);
u32 cri_utf_column_count(void*);s32 cri_utf_get_u16(void*,s32,s32);s32 cri_utf_get_u32(void*,s32,s32);extern s32 cpk_checksum_enabled;
s32 cpk_itoc_find_entry(Pair*p,Info*out,s32 id){u16 key=id; s32 a=cpk_itoc_search_id(p->a,key,p->ca);s32 b=cpk_itoc_search_id(p->b,key,p->cb);out->id=key;
if(a>=0){if(b!=(s32)0x80000000)b=-b;out->value=cpk_itoc_compute_offset(p,a,b,p->id);out->a=cri_utf_get_u16(p->a,a,1);out->b=cri_utf_get_u16(p->a,a,2);if(cri_utf_column_count(p->a)>=4U)out->flags=cri_utf_get_u32(p->a,a,3);else out->flags=0;}
else if(b>=0){if(a!=(s32)0x80000000)a=-a;out->value=cpk_itoc_compute_offset(p,a,b,p->id);out->a=cri_utf_get_u32(p->b,b,1);out->b=cri_utf_get_u32(p->b,b,2);if(cri_utf_column_count(p->b)>=4U)out->flags=cri_utf_get_u32(p->b,b,3);else out->flags=0;}else return 0;
if(out->a==0||cpk_checksum_enabled!=1)out->flags=0;return 1;}