typedef struct GfxState { u32 p0,p4; u32 *head; } GfxState;
extern GfxState *D_08AE9C88;
extern void gu_set_scissor_rect(GfxState *,s32,s32,s32,s32);
void gu_scissor(s32 a,s32 b,s32 c,s32 d){gu_set_scissor_rect(D_08AE9C88,a,b,c,d);}
void sceGuStencilFunc(s32 a,s32 b,s32 c){u32 *p=D_08AE9C88->head;*p=(c<<16)|(b<<8)|a|0xDC000000;D_08AE9C88->head=p+1;}
void gu_set_logic_op(s32 a){u32 *p=D_08AE9C88->head;*p=(a&15)|0xE6000000;D_08AE9C88->head=p+1;}
typedef struct Collection { u8 pad[0x18]; s32 *a18,*a1c,*a20,*a24; void *p28; s32 n2c,n30,n34,n38; } Collection;
s32 gmo_part_prepare_draw_resources(s32,s32); s32 gmo_texture_prepare_draw_resources(s32,s32);
s32 gmo_prepare_draw_resources(Collection *p,s32 a) { s32 ok,i; if(p) { ok=1; i=0; if(p->n30>0) do { s32 x=p->a1c[i]; i++; ok=gmo_part_prepare_draw_resources(x,a)==0?0:ok; }while(i<p->n30); i=0; if(p->n38>0) do { s32 x=p->a24[i]; i++; ok=gmo_texture_prepare_draw_resources(x,a)==0?0:ok; }while(i<p->n38); return ok; } return 0; }