extern void memset(void*,int,int); extern void libc_copy_cstring_padded(void*,const void*,int);
extern char pspm_error_buffer[]; extern void (*D_08AE459C)(int,char*); extern int D_08AE45A0;
void pspm_report_error(const char*p){libc_copy_cstring_padded(pspm_error_buffer,p,255);{void (*cb)(int,char*)=D_08AE459C;if(cb)cb(D_08AE45A0,pspm_error_buffer);}}
extern int pspm_mixer_handle[]; extern void pspm_resampler_update_all(void);extern void pspmmix_update(int);
void pspm_fill_output_callback(int a){pspm_resampler_update_all();pspmmix_update(pspm_mixer_handle[a]);}
typedef struct {s8 active,flag,kind,pad;char gap[132];int x,y;} Obj;
extern Obj pspmmix_instance;extern int D_08AE45C0;
static inline Obj *take_obj(void){Obj*p=0;int i;for(i=0;i<1;i++){if(!(&pspmmix_instance)[i].active){p=&(&pspmmix_instance)[i];break;}}return p;}
Obj *PSPMMIX_Create(int a,int unused,int*c){Obj*r=0,*p=0;if(c){p=take_obj();if(p){p->kind=a;p->x=c[0];p->y=c[1];p->active=1;p->flag=0;r=p;}}return r;}
void pspmmix_init(void){if(!D_08AE45C0)memset(&pspmmix_instance,0,0x198);D_08AE45C0++;}