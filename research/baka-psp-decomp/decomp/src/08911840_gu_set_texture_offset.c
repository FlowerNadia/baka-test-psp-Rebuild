typedef struct{u32 a,b;u32 *p;}GuState;extern GuState *D_08AE9C88;
static inline void emit(u32 cmd,u32 a){u32*p=D_08AE9C88->p;*p++=(cmd<<24)|a;D_08AE9C88->p=p;}
static inline u32 bits(f32 x){union{f32 f;u32 u;}v;v.f=x;return v.u;}
void gu_set_texture_offset(f32 a,f32 b){emit(0x4A,bits(a)>>8);emit(0x4B,bits(b)>>8);}
void gu_flush_texture_cache(void){emit(0xCB,0);}
void gu_set_texture_lod_slope(f32 a){emit(0xD0,bits(a)>>8);}
s32 gmo_validate_header(s32,s32);s32 gmo_find_model_chunk(s32,s32,s32);s32 resource_load_chunks(s32,s32);
s32 gmo_load_model_from_memory(s32 a,s32 b,s32 c,s32 d){s32 r=0;if(a){if(b){if(gmo_validate_header(b,c)){s32 n=gmo_find_model_chunk(b,c,d);if(n)r=resource_load_chunks(a,n);}}}return r;}