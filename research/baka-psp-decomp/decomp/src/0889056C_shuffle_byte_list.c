typedef struct {char pad[20];void(*seed)(s32);s32(*rand)(s32);char pad2[52];s32(*time)(void);} Rng;
extern Rng D_0893C00C;
void shuffle_byte_list(u8 *dst,u8 *src,s16 count){
s32 seed,remain,i,j,last,k;u8 *base,*out,*p;
seed=D_0893C00C.time();
if(count==0)return;
base=dst;
if(count==1){*dst=*src;}else{
last=count-1;
remain=count;for(i=0;i<count;i++){
out=(u8*)(i+(u32)base);
if(remain==1){*out=*src;*src=0;}
else {
D_0893C00C.seed(seed);k=D_0893C00C.rand(remain);
*out=*(u8*)((u32)src+k);j=k;
for(;j<last;j++)src[j]=src[j+1];
remain--;
if(remain<=0)break;
src[remain]=0;seed+=2;
}

}
}
}