/* Volatile entries prohibit speculation of the first load into the remainder branch delay; predict slti in the delay slot instead. */
extern s32 aix_demux_get_track_count(s32);extern void adxt_set_zero_skip(s32,s32);
typedef struct {s32 a,b,handle,d; s32 entries[1];} Obj5;
void aixp_set_track_flag_98(Obj5 *a,s32 b){s32 i=0,n,r; volatile s32 *p;n=aix_demux_get_track_count(a->handle);if(n<=0)return;p=a->entries;r=n&3;
if(__builtin_expect(n>=2,0)){if(r==0)goto four;if(__builtin_expect(r>=2,0)){if(r>=3){adxt_set_zero_skip(a->entries[0],b);p=&a->entries[1];i=1;}adxt_set_zero_skip(*p,b);i++;p++;}}
adxt_set_zero_skip(*p,b);i++;p++;if(i>=n)return;
four:do{adxt_set_zero_skip(*p,b);p++;adxt_set_zero_skip(*p,b);p++;adxt_set_zero_skip(*p,b);p++;adxt_set_zero_skip(*p,b);i+=4;p++;}while(i<n);}