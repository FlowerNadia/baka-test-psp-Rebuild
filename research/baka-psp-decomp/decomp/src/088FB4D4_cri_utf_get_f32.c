s32 cri_utf_find_column(s32,s32);s32 cri_utf_get_string(s32,s32,s32);s32 cri_utf_get_u8(s32,s32,s32);s64 cri_utf_get_be64(s32,s32,s32);
s32 cri_utf_get_string_by_name(s32 a,s32 b,s32 c){s32 t=cri_utf_find_column(a,c),r=0;if(t>=0)r=cri_utf_get_string(a,b,t);return r;}
s32 cri_utf_get_u8_by_name(s32 a,s32 b,s32 c){s32 t=cri_utf_find_column(a,c),r=0;if(t>=0)r=cri_utf_get_u8(a,b,t);return r;}
s64 cri_utf_get_be64_by_name(s32 a,s32 b,s32 c){s32 t=cri_utf_find_column(a,c);s64 r=0;if(t>=0)r=cri_utf_get_be64(a,b,t);return r;}
typedef struct {u8 pad[8];u8 hasDefault,hasData;u16 offset;u8 padC[12];f32 value;u8 pad1C[12];} Field;
typedef struct{u8 pad[0x24];u8 *data;u8 pad28[6];u16 stride;u32 count;Field*fields;} Table;
f32 cri_utf_get_f32(Table*p,u32 i,s32 n){Field*f=p->fields+n;union{u32 u;f32 f;}v;v.f=0.0f;if(f->hasData && i<p->count){u8*d=p->data+p->stride*i+f->offset;v.u=(d[0]<<24)|(d[1]<<16)|(d[2]<<8)|d[3];}else if(f->hasDefault)v.f=f->value;return v.f;}