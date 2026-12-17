typedef struct {s32 kind,sign,exp;u64 fraction;u32 pad[2];} Unpacked;
typedef union {f64 value;u32 words[4];} Raw;
extern void __unpack_d(void*,Unpacked*);
extern u64 soft_pack_f64(Unpacked*);
extern u32 soft_make_f32(s32,s32,s32,u32);
u64 __negdf2(f64 a){Unpacked n;Raw bits;bits.value=a;__unpack_d(&bits,&n);n.sign=n.sign==0;return soft_pack_f64(&n);}
u32 soft_truncate_f64_to_f32(f64 a){Unpacked n;Raw bits;bits.value=a;__unpack_d(&bits,&n);return soft_make_f32(n.kind,n.sign,n.exp,(u32)(n.fraction>>30)|((n.fraction&0x3fffffffULL)!=0));}
typedef struct {u32 a,b;u32*commands;} Gu;extern Gu*D_08AE9C88;
static inline void emit(u32 cmd,u32 val){u32*p=D_08AE9C88->commands;*p++=(cmd<<24)|val;D_08AE9C88->commands=p;}
static inline void pair(u32 a,u32 b){u32*p=D_08AE9C88->commands;D_08AE9C88->commands=p+2;p[0]=a;p[1]=b;}
void gu_set_color_test(u32 a,u32 b,u32 c){b=__builtin_allegrex_ins(b,0,24,8);c=__builtin_allegrex_ins(c,0,24,8);emit(0xd8,a);pair(b|0xd9000000,c|0xda000000);}
extern f32 D_08956D18;
extern void gmo_material_apply_channel(void*,s32,s32,f32*,s32,f32);
void gmo_material_set_alpha_86(void*p,f32 value){f32 v;if(p){v=value;gmo_material_apply_channel(p,0x86,0,&v,1,D_08956D18);}}