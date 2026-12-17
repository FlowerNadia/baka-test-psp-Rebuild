u16 *script_lookup_text_with_hook(u16); s32 script_test_local_flag(u16);s32 script_local_flag_list_step(u16*);s32 script_test_global_flag(u16);s32 script_global_flag_list_step(u16*);
static inline u16 *rshort(u16*p,s32 v,s32 one){if(v==one)p=script_lookup_text_with_hook(p[v]);else p+=v;return p;}
static inline u16 *rlong(u16*p,s32 v,s32 one){if(v==one)p=script_lookup_text_with_hook(p[2]);else p+=3;return p;}
static inline u16 *resolve(u16*p,s32 v,s32 op){if(op==0xff79||op==0xff7a)return rshort(p,v,1);return rlong(p,v,1);}
u16 *script_resolve_flag_branch(u16 *p){s32 v;
switch((u32)(p[0]-0xff79)){
case 6:return script_lookup_text_with_hook(p[1]);
case 4:v=script_test_local_flag(p[1]);goto common;
case 2:v=(u16)(script_test_local_flag(p[1])^1);goto common;
case 5:v=script_test_global_flag(p[1])&255;goto common;
case 3:v=(u16)(script_test_global_flag(p[1])^1);goto common;
case 0:v=script_local_flag_list_step(p);goto common;
case 1:v=script_global_flag_list_step(p)&255;goto common;
default:return p;
}common:p=resolve(p,v,p[0]);return p;}