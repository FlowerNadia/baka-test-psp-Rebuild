extern s32 mt19937_state_index;
extern u32 D_0895A44C[],mt19937_state_words[];
extern u8 D_7FFFFFFF,D_9D2C5680;
extern void mt19937_seed(u32);
u32 mt19937_next_u32(void){
s32 index=mt19937_state_index;u32 y;s32 base=(s32)mt19937_state_words;
if(index>=624){s32 k;u32*p;s32 uninitialized=625;u32 high=0x80000000,low=(u32)&D_7FFFFFFF;s32 mag=(s32)D_0895A44C;
if(index==uninitialized)mt19937_seed(5489);
k=0;p=(u32*)base;
do{y=(p[0]&high)|(p[1]&low);p[0]=p[397]^(y>>1)^*(u32*)(((y&1)*4)+mag);k++;p++;}while(k<227);
if(k<623){do{y=(p[0]&high)|(p[1]&low);p[0]=p[-227]^(y>>1)^*(u32*)(((y&1)*4)+mag);k++;p++;}while(k<623);}
y=(((u32*)base)[623]&high)|(mt19937_state_words[0]&low);
y=((u32*)base)[396]^(y>>1)^*(u32*)(((y&1)*4)+mag);mt19937_state_index=0;mt19937_state_words[623]=y;index=mt19937_state_index;}
u32 v=mt19937_state_words[mt19937_state_index++];s32 t=v^(v>>11);s32 r=t^((t<<7)&(s32)&D_9D2C5680);u32 z=r^((r<<15)&0xefc60000);return z^(z>>18);
}
