extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void);
void adxstmf_set_boundary_callback(volatile s32 *a,s32 b,s32 c){adxstmf_enter_noop();a[16]=c;a[15]=b;adxstmf_leave_noop();}
void adxstmf_reset_read_state(void *a){s32 v=3;*(s32*)((char*)a+0x38)=0;*(s32*)((char*)a+0x50)=0;if(*(s32*)((char*)a+0x18))v=2;*((s8*)a+1)=v;*((s8*)a+2)=0;*(s32*)((char*)a+0x28)=0;*(s32*)((char*)a+0x2c)=0;*((s8*)a+0x4b)=1;}
s32 adxstmf_get_sector_position(s32*a){s32 r=0;adxstmf_enter_noop();if(a[2])r=a[23];adxstmf_leave_noop();return r;}
s32 adxstmf_set_sector_position(s32*a,s32 b){s32 x,r;adxstmf_enter_noop();x=a[6];a[23]=b;if(x<b)a[23]=x;r=a[23];adxstmf_leave_noop();return r;}