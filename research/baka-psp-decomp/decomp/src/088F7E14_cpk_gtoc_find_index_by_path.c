extern volatile s32 D_08AE7578;
void cri_decrement_counter_7578(void){D_08AE7578-=1;D_08AE7578;}
typedef s32 (*Cmp)(s32,s32,s32);
s32 cpk_gtoc_binary_search_range(s32 lo,s32 hi,s32 a,s32 b,Cmp cmp){s32 mid,r,out;loop:mid=(lo+hi)/2;r=cmp(mid,a,b);out=mid;if(r){if(lo<hi){if(r>=0){lo=mid+1;goto loop;}hi=mid;if(mid>0){if(mid!=lo){hi=mid-1;goto loop;}goto fail;}goto loop;}fail:out=-1;}return out;}
extern s32 cpk_gtoc_compare_member_path(s32,s32,s32);extern s32 cpk_gtoc_find_id_in_range(s32,s32,s32);
typedef struct {void *search;void *cmp;} Search;
extern s32 cpk_gtoc_find_member_index(s32,s32,s32,void*,Search*);
s32 cpk_gtoc_find_index_by_path(s32 a,s32 b,s32 c,void*d){Search x;x.search=cpk_gtoc_binary_search_range;x.cmp=cpk_gtoc_compare_member_path;return cpk_gtoc_find_member_index(a,b,c,d,&x);}
s32 cpk_gtoc_find_index_by_id(s32 a,s32 b,s32 c,s16 d){s16 key=d;Search x;x.search=cpk_gtoc_find_id_in_range;x.cmp=0;return cpk_gtoc_find_member_index(a,b,c,&key,&x);}