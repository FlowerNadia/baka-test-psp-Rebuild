extern char D_0894FF20[], D_0894FEF0[];
extern void adxt_stop_player(void*);
extern void adx_lock_type_1(void),adx_unlock_type_1(void),adx_report_error(char*);
extern void *sjmem_create(void*,s32);
extern void adxt_start_decoder_sj(void*,void*),adxt_set_zero_skip(void*,s32);
static s32 swap(s32 x){return ((u32)x>>24)|((x>>8)&0xff00)|((x<<8)&0xff0000)|(x<<24);}
void adxt_StartMemIdx(u8 *a,s32*b,s32 i){
void *p;
if(!a||!b||i<0){adx_report_error(D_0894FF20);return;}
adxt_stop_player(a);
if((i>=swap(b[1]))|(i<0))return;
adx_lock_type_1();
p=sjmem_create((u8*)b+swap(b[i*2+2]),0x40000000);
if(!p){adx_unlock_type_1();adx_report_error(D_0894FEF0);return;}
a[2]=2;adxt_start_decoder_sj(a,p);adxt_set_zero_skip(a,0);adx_unlock_type_1();
}