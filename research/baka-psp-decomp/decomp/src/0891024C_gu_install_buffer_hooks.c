extern s32 D_08AE9C40[];typedef void(*Callback)(s32,s32,s32);typedef struct{s32 a,b;Callback c,d;}Callbacks;extern Callbacks D_08AEA178;
void gu_install_buffer_hooks(s32 a,s32 b,Callback c,Callback d){D_08AEA178.a=a;D_08AEA178.b=b;D_08AEA178.c=c;D_08AEA178.d=d;c(D_08AE9C40[9],D_08AE9C40[15],D_08AE9C40[16]);{volatile s32 *v=D_08AE9C40;s32 z=v[10];s32 x=v[9];s32 y=v[11];d(x,y,z);}}
