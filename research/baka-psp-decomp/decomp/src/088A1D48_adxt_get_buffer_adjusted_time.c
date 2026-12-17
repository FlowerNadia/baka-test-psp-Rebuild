typedef struct {u8 pad0;s8 kind;u8 pad2[2];void *a;u8 pad8[128];s32 offset;u8 pad8c[24];s32 offset2;} Audio;
extern void adx_enter_noop(void),adx_leave_noop(void);
extern s32 adxsjd_get_total_samples(void*),adxsjd_get_sample_rate(void*),adxsjd_get_output_bits_per_sample(void*),adxsjd_get_decoded_samples(void*),adxt_GetNumSmplObuf(Audio*,s32);
void adxt_get_buffer_adjusted_time(Audio *obj,s32 *out,s32 *unit){
s32 n;
adx_enter_noop();
if((u8)(obj->kind-3)<2){
*unit=adxsjd_get_sample_rate(obj->a);
n=adxsjd_get_decoded_samples(obj->a);
*out=n-adxt_GetNumSmplObuf(obj,0)+obj->offset2;
}else if(obj->kind==5){
*out=adxsjd_get_total_samples(obj->a);
*unit=adxsjd_get_sample_rate(obj->a);
*out*=16/adxsjd_get_output_bits_per_sample(obj->a);
*out+=obj->offset2;
}else{*out=0;*unit=1;}
*out+=obj->offset;
if(*out<0)*out=0;
adx_leave_noop();
}