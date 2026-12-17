typedef struct {char pad[20];void(*seed)(s32);s32(*rand)(s32);char pad2[52];s32(*time)(void);} Rng;
extern Rng D_0893C00C;
void shuffle_u16_list(u16 *dst,u16 *src,s16 count){
s32 seed,remain,i,j,k;
seed=D_0893C00C.time();
if(count==0)return;
if(count==1){*dst=*src;}else{
remain=count;
for(i=0;i<count;i++){
if(remain==1){dst[i]=*src;*src=0;}
else{
D_0893C00C.seed(seed);k=D_0893C00C.rand(remain);
dst[i]=src[k];
for(j=k;j<count-1;j++)src[j]=src[j+1];
remain--;
if(remain<=0)break;
src[remain]=0;seed+=2;
}
}
}
}