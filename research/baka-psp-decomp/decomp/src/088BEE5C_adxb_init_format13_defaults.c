extern void aixp_enter_noop(void),aixp_lock(void),aixp_unlock(void),aixp_leave_noop(void);
extern s32 aixp_create_impl(void*,s32,s32,s32,s32);
s32 aixp_create(s32 a,s32 b,s32 c,s32 d){s32 v[3],r;aixp_enter_noop();v[0]=a;v[1]=b;v[2]=0;aixp_lock();r=aixp_create_impl(v,c,d,0,0);aixp_unlock();aixp_leave_noop();return r;}
s32 aixp_create_with_handles(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){s32 v[3],r;aixp_enter_noop();v[0]=a;v[1]=b;v[2]=0;aixp_lock();r=aixp_create_impl(v,c,d,e,f);aixp_unlock();aixp_leave_noop();return r;}
extern char D_0894DE4C[];
extern void adx_report_error(char*);
s32 adxb_get_channel_count(s8*p){if(!p){adx_report_error(D_0894DE4C);return -1;}return p[14];}
#define F(o,t) (*(volatile t*)((char*)arg0+(o)))
#define R(o,t) (*(t*)((char*)arg0+(o)))
void adxb_init_format13_defaults(void *arg0) {
 F(2,s16)=1;F(0x14,s32)=0xBB80;F(0xE,s8)=2;F(0xD,s8)=0x10;F(0x18,s32)=0x7FFFFFFF;F(0xF,s8)=0x7F;
 F(0x50,s32)=2;F(0x54,s32)=0x7F;F(0x58,s32)=0x400;F(0x5C,s32)=R(0x3C,s32);F(0x60,s32)=R(0x40,s32);F(0x64,s32)=R(0x44,s32);
 F(0xDF,s8)=0;F(0x10,s32)=0x400;F(0x8C,s32)=0;F(0x1C,s16)=0;F(0x24,s16)=0;F(0x26,s16)=0;F(0x20,s32)=0;
 F(0x28,s32)=0;F(0x2C,s32)=0;F(0x30,s32)=0;F(0x34,s32)=0;F(0x88,s32)=0;F(0xDE,s8)=0;
}