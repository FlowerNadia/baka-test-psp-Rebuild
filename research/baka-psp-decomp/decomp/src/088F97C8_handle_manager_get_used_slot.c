extern void cri_report_error_code(s32,char*,s32);extern char D_08954714[];
typedef struct Pool {s32 stride,count,pad[2];char*data;s8*used;} Pool;
void*handle_manager_get_used_slot(Pool*p,s32 i){void*r;if(__builtin_expect(i>=p->count,0)){cri_report_error_code(0,D_08954714,-2);r=0;}else{r=0;if(__builtin_expect(p->used[i]!=0,1))r=p->data+i*p->stride;}return r;}