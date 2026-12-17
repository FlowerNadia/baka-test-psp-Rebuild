/* identical to adxsjd_get_samples_per_block (matched), with its names changed by decompdecomp */
extern void adxb_get_output_bits_per_sample(void *);
extern void adxb_pool_init(void);
extern void *memset(void *, int, unsigned int);
extern volatile s32 adxsjd_init_refcount;
extern u8 adxsjd_handle_pool[];
void adxsjd_get_output_bits_per_sample(void **a) { adxb_get_output_bits_per_sample(a[1]); }
void adxsjd_init(void) {
 if (adxsjd_init_refcount == 0) { adxb_pool_init(); memset(adxsjd_handle_pool,0,0xB40); }
 adxsjd_init_refcount++;
}
void adxsjd_finish(void) { adxsjd_init_refcount--; if (adxsjd_init_refcount == 0) memset(adxsjd_handle_pool,0,0xB40); }
void adxsjd_reset_counters(u8 *a) {
 *(s32*)(a+0x38)=0x7FFFFFFF; *(s32*)(a+0x3C)=-1;
 *(s32*)(a+0xAC)=0; *(s32*)(a+0xA0)=0; *(s32*)(a+0x2C)=0;
 *(s32*)(a+0x30)=0; *(s32*)(a+0x34)=0; *(s32*)(a+0x40)=0;
 *(s32*)(a+0x44)=0; a[3]=0; *(s32*)(a+0xA8)=0;
}