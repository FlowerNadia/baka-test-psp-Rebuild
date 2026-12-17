extern void func_088FE408(s32,s32,s32);
extern s32 D_08962F88;
extern void runtime_construct_array(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
s32 runtime_write_array_cookie(char *a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g,s32 h,s32 off) {
 volatile s32 *p;
 if(off) {p=(volatile s32*)(a-off); p[0]=b; p[1]=~c;} return 0;
}
s32 runtime_checked_array_bytes(s32 a,s32 b,s32 off) {
 s32 *p, value=0, n;
 if(off) {p=(s32*)(a-off); value=p[0]; n=~p[1]; if(value!=b*n)func_088FE408(b*n,b,n);}
 return value;
}
void runtime_construct_array_with_cookie(s32 a,s32 b,s32 c,s32 d,s32 e) {runtime_construct_array(a,b,c,0,d,e,0,0,0,1,0,D_08962F88);}
void runtime_construct_array_in_place(s32 a,s32 b,s32 c,s32 d,s32 e) {runtime_construct_array(a,b,c,0,d,e,0,0,0,0,0,D_08962F88);}
