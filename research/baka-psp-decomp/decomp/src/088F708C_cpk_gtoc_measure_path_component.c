s32 cpk_gtoc_measure_path_component(s8 *path, s32 *off, s32 *len) {
s32 i=*off; s32 n=0;
if(path[i]=='/'){s32 t=i+1;*off=t;i=t;}
for(;;n++){s8 ch=path[i+n];if((ch=='/')|(ch==0))break;}
*len=n;
{struct {s32 r;} result={1}; if(n==0)result.r=0;return result.r;}
}