typedef struct Col { u8 pad[0x18]; s32 *a18,*a1c,*a20,*a24,*a28; s32 n2c,n30,n34,n38,n3c; } Col;
void gmo_step_motion_crossfade(void);
void animation_update_and_apply(s32,Col*,f32,s32);
void gmo_texture_animate(s32,Col*,f32,s32);
void gmo_animate(Col*p,s32 a,f32 f) { s32 i; if(p) { i=0; gmo_step_motion_crossfade(); if(p->n3c>0) do { animation_update_and_apply(p->a28[i],p,f,a); i++; }while(i<p->n3c); i=0; if(p->n38>0) do { gmo_texture_animate(p->a24[i],p,f,a); i++; }while(i<p->n38); } }