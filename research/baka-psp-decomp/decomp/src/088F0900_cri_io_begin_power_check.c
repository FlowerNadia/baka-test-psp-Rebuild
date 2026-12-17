/* identical to adxstmf_service_devices (matched), with its names changed by decompdecomp */
extern void cri_power_clear_event_bit_18(void),cri_power_get_event_flags(void),sceKernelCheckCallback(void);
void cri_io_begin_power_check(void){cri_power_clear_event_bit_18();sceKernelCheckCallback();cri_power_get_event_flags();}
s32 adxstmf_query_sector_position(s32 *p,s32 *out){s32 r;cri_power_clear_event_bit_18();r=0;cri_power_clear_event_bit_18();if(p[2])r=p[23];cri_power_get_event_flags();*out=r;cri_power_get_event_flags();return 1;}
s32 adxstmf_get_refill_limits(s32 *p,s32 *a,s32 *b){cri_power_clear_event_bit_18();*a=p[8];*b=p[7];cri_power_get_event_flags();return 1;}
s32 adxstmf_get_sj(s32 *p){s32 r;cri_power_clear_event_bit_18();r=p[1];cri_power_get_event_flags();return r;}