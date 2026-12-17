extern s32 aix_demux_get_track_count(s32); extern void adxt_StartSj(s32,s32);extern void aixp_report_error(char*);extern char D_0894E8E4[];
typedef struct {s8 pad[3];s8 limit;s32 p4; s32 handle;s32 p12; s32 entries[32];s32 other[32];} Obj;
s32 aixp_start_track_streams(Obj *p){s32 i,n,r; s32 *q,*a,*b;
n=aix_demux_get_track_count(p->handle);if(p->limit<n){aixp_report_error(D_0894E8E4);return 0;}
i=0;if(n<=0)goto done;q=(s32*)((u8*)p+8);r=n&3;
if(__builtin_expect(n>=2,0)){if(r==0)goto four;if(__builtin_expect(r>=2,1)){if(r>=3){adxt_StartSj(p->entries[0],q[36]);i=1;}adxt_StartSj(p->entries[i],q[i+36]);i++;}}
adxt_StartSj(p->entries[i],q[i+36]);i++;if(i>=n)goto done;
four:b=(s32*)((i*4)+(u32)q+156);a=(s32*)((i*4)+(u32)p+28);do{adxt_StartSj(a[-3],b[-3]);i+=4;adxt_StartSj(a[-2],b[-2]);adxt_StartSj(a[-1],b[-1]);adxt_StartSj(a[0],b[0]);a+=4;b+=4;}while(i<n);done:return 1;}