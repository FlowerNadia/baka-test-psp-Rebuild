typedef struct{char a;char pad[3];s32 b,c,d,e,f;char g;char pad2[3];s32 h,i,j,k;void(*cb)(s32,s32);s32 x,y;void(*cb2)(s32,s32);s32 x2,y2;} F;
extern char D_0894F9F8[],D_0894FA2C[];void acs_report_error(char*);
s32 acsfdr_invoke_start_callback(F*p){void(*cb)(s32,s32)=p->cb;if(__builtin_expect(cb!=0,0)){cb(p->x,p->y);return 1;}return 0;}
s32 acsfdr_invoke_end_callback(F*p){void(*cb)(s32,s32)=p->cb2;if(__builtin_expect(cb!=0,0)){cb(p->x2,p->y2);return 1;}return 0;}
F*ACSFDR_Create(F*p,u32 n){if(!p){acs_report_error(D_0894F9F8);return 0;}if(n<68){acs_report_error(D_0894FA2C);return 0;}p->k=-960;p->a=0;p->b=0;p->c=0;p->d=0;p->e=0;p->f=0;p->g=0;p->h=-960;p->i=0;p->j=-960;p->cb=0;p->x=0;p->y=0;p->cb2=0;p->x2=0;p->y2=0;return p;}
void acsfdr_reset(F*p){if(p){p->k=-960;p->a=0;p->b=0;p->c=0;p->d=0;p->e=0;p->f=0;p->g=0;p->h=-960;p->i=0;p->j=-960;p->cb=0;p->x=0;p->y=0;p->cb2=0;p->x2=0;p->y2=0;}}