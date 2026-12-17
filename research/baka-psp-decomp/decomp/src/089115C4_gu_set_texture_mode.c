extern s32 D_08AE9C88;
extern void gu_set_context_texture_mode(s32,s32,s32,s32,s32);
void gu_set_texture_mode(s32 a,s32 b,s32 c,s32 d){gu_set_context_texture_mode(D_08AE9C88,a,b,c,d);}