extern s32 cri_utf_find_column(s32,s32),cri_utf_get_u32(s32,s32,s32),cri_utf_get_s32(s32,s32,s32);
extern f32 cri_utf_get_f32(s32,s32,s32);
s32 cri_utf_get_u32_by_name(s32 a,s32 b,s32 c){s32 t=cri_utf_find_column(a,c),r=0;if(t>=0)r=cri_utf_get_u32(a,b,t);return r;}
s32 cri_utf_get_s32_by_name(s32 a,s32 b,s32 c){s32 t=cri_utf_find_column(a,c),r=0;if(t>=0)r=cri_utf_get_s32(a,b,t);return r;}
f32 cri_utf_get_f32_by_name(s32 a,s32 b,s32 c){s32 t=cri_utf_find_column(a,c);f32 r=0.0f;if(t>=0)r=cri_utf_get_f32(a,b,t);return r;}
typedef struct{u8 pad[8];u8 flag8,flag9;u16 offset;u8 padC[12];s32 value;u8 pad1C[12];} Entry;
typedef struct{u8 pad[0x1c];s32 base;s32 unused20;u8*data;u8 pad28[6];u16 stride;u32 count;Entry*entries;} Obj;
s32 cri_utf_get_string(Obj*p,u32 index,s32 field){Entry*e=&p->entries[field];s32 v=0,r;if(e->flag9&&(r=0,index<p->count)){u8*d=p->data+p->stride*index+e->offset;s32 x=(d[0]<<24)|(d[1]<<16)|(d[2]<<8)|d[3];if(x)r=p->base+x;}else{if(e->flag8)v=e->value;r=v;}return r;}