typedef struct M6{f32 v[16];}M6;
typedef struct G6{u8 p0[24];u32 flags;u8 p1c[88];s32 state74;u8 p78[24];M6 *a90,*a94,*a98,*a9c,*aa0,*aa4;u8 pa8[20];u32 status[2];M6 *base[2];s32 mode;}G6;
typedef struct Cmd6{u32 a,b;u32*current;u32 end;}Cmd6;
extern G6 gmo_command_context;
extern u32 *gmo_command_cursor;
extern volatile const f32 D_08956F3C;
extern void gmo_mat4_set_translation_scale(M6*,f32,f32,f32,f32,f32,f32);
extern void gmo_mat4_multiply(M6*,M6*,M6*),gmo_apply_uv_transform_matrix(M6*,M6*,M6*),gmo_mat4_normalize_basis_zero_translation(M6*,M6*);
void gmo_emit_texture_matrix(void){
 M6 m,t;
 s32 mode;u32 flags,kind;f32 one;
 M6 *a,*b;
 Cmd6 *ctx;
 u32 *dst,*src;u32 **slot; s32 i;
 if(!(gmo_command_context.flags&0x02000000))return;
 one=D_08956F3C;
 gmo_mat4_set_translation_scale(&m,0.0f,0.0f,0.0f,one,one,one);
 mode=gmo_command_context.mode;
 if(mode){
 if(__builtin_expect(gmo_command_context.a9c!=0,1))gmo_apply_uv_transform_matrix(&m,&m,gmo_command_context.a9c);
 if(__builtin_expect(gmo_command_context.aa0!=0,1))gmo_apply_uv_transform_matrix(&m,&m,gmo_command_context.aa0);
 }
 if(__builtin_expect(gmo_command_context.base[mode]!=0,1))gmo_mat4_multiply(&m,&m,gmo_command_context.base[mode]);
 flags=gmo_command_context.status[mode];
 kind=flags&0xf00;
 if(kind){
 a=gmo_command_context.a90;b=gmo_command_context.a94;
 if(kind==0x100)a=0;
 if(gmo_command_context.state74)b=0;
 if(flags&0x8000){
 one=D_08956F3C;
 gmo_mat4_set_translation_scale(&t,0.0f,0.0f,0.0f,one,one,one);
 if(a)gmo_mat4_multiply(&t,&t,a);
 if(b)gmo_mat4_multiply(&t,&t,b);
 gmo_mat4_normalize_basis_zero_translation(&t,&t);
 gmo_mat4_multiply(&m,&m,&t);
 }else{
 if(a)gmo_mat4_multiply(&m,&m,a);
 if(b)gmo_mat4_multiply(&m,&m,b);
 }
 }
 if((flags&15)==0){if(__builtin_expect(gmo_command_context.aa4!=0,1))gmo_apply_uv_transform_matrix(&m,&m,gmo_command_context.aa4);}
 else if((flags&15)==2){if(__builtin_expect(gmo_command_context.a98!=0,1))gmo_mat4_multiply(&m,&m,gmo_command_context.a98);}
 ctx=(Cmd6*)((u8*)&gmo_command_cursor-8);
 if(ctx->end<(u32)ctx->current+52){ctx->end=0;return;}
 slot=&gmo_command_cursor;
 {u32 *head=*slot;*head=0x40000000;head++;*slot=head;dst=head;}
 src=(u32*)&m;
 {u32 tag=0x41000000;i=3;
 again:{
 u32 a=src[0],b=src[1],c=src[3];u32*save;
 *dst++=(a>>8)|tag;
 save=dst;
 save[0]=(b>>8)|tag;
 src+=4;dst+=2;
 save[1]=(c>>8)|tag;
 }if(--i>=0)goto again;}
 *slot=dst;
}