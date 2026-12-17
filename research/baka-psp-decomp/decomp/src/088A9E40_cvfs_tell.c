typedef struct{u32 pad;void*p;}Obj;
extern void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(const char*),adxsjd_set_key_string(void*,s32);
extern char D_0894A640[];
void adxt_SetKeyString(Obj*p,s32 a){adx_enter_noop();if(!p)adx_report_error(D_0894A640);else adxsjd_set_key_string(p->p,a);adx_leave_noop();}
extern void (*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;
extern char D_0894B108[],D_0894B120[],D_0894B13C[],D_0894B154[],D_0894B170[],D_0894B188[];
static inline void report(const char*m,s32 zero){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,m,zero);}
typedef s32(*CvFn)(s32,s32,s32,s32);typedef struct{CvFn f[26];}CvVt;typedef struct{CvVt*vt;s32 handle;}CvFile;
s32 cvfs_tell(CvFile*p,s32 a,s32 b,s32 c){s32 r;if(!p){report(D_0894B120,0);return 0;}r=0;if(p->vt->f[7])r=p->vt->f[7](p->handle,a,b,c);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B108,0);return r;}
s32 cvfs_seek(CvFile*p,s32 a,s32 b,s32 c){s32 r;if(!p){report(D_0894B154,0);return 0;}r=0;if(p->vt->f[6])r=p->vt->f[6](p->handle,a,b,c);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B13C,0);return r;}
s32 cvfs_request_read(CvFile*p,s32 a,s32 b,s32 c){s32 r;if(!p){report(D_0894B188,0);return 0;}r=0;if(p->vt->f[8])r=p->vt->f[8](p->handle,a,b,c);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B170,0);return r;}
