typedef struct {u8 pad0; s8 kind;u8 pad2[2];void *a;u32 pad8;void *b;u8 pad10[120];s32 offset;} Audio1C6C;
extern void adx_enter_noop(void),adx_leave_noop(void);
extern void adx_output_get_sample_counter_and_rate(void*,s32*,s32*);
extern s32 adxsjd_get_total_samples(void*),adxsjd_get_sample_rate(void*),adxsjd_get_output_bits_per_sample(void*);
void adxt_get_output_time(Audio1C6C *obj,s32 *out,s32 *unit){
 adx_enter_noop();
 if((u8)(obj->kind-3)<2) {adx_output_get_sample_counter_and_rate(obj->b,out,unit);}
 else if(obj->kind==5) {
 *out=adxsjd_get_total_samples(obj->a);
 *unit=adxsjd_get_sample_rate(obj->a);
 *out *= 16/adxsjd_get_output_bits_per_sample(obj->a);
}else {*out=0;*unit=1;}
 *out += obj->offset;
 adx_leave_noop();
}