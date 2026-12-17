/* identical to acsvhl_finish (matched), with its names changed by decompdecomp */
typedef struct {void *a,*handle; char work[0x44]; s32 state; s8 flag; char pad[3]; s32 a54,a58,a5C;} VHL;
extern void adxt_destroy_player(void*);
extern s32 acs_report_error(const char*);
extern void *ACSFDR_Create(void*,s32);
extern void acsfdr_start_fade(void*,s32,s32,s32,s32);
extern void memset(void*,s32,s32);
extern char D_0894D4E4[],D_0894D514[],D_0894D47C[],D_0894D4B0[];
void acssbadx_destroy_handle(VHL*p) {if(p->handle){adxt_destroy_player(p->handle);p->handle=0;}}
s32 ACSVHL_Init(VHL*p) {if(p->handle){acs_report_error(D_0894D4E4);return 0;} p->handle=ACSFDR_Create(p->work,0x44);if(!p->handle){acs_report_error(D_0894D514);return 0;}acsfdr_start_fade(p->handle,0,0,0,0);return 1;}
void acsvhl_reset_fields(VHL*p){if(p){p->a=0;p->handle=0;memset(p->work,0,0x44);p->a5C=120;p->a54=30;p->a58=60;p->state=0;p->flag=0;}}
VHL *ACSVHL_Create(VHL*p,u32 size){if(!p){acs_report_error(D_0894D47C);return 0;}if(size<0x60){acs_report_error(D_0894D4B0);return 0;}p->a=0;p->handle=0;memset(p->work,0,0x44);p->a58=60;p->a5C=120;p->state=0;p->flag=0;p->a54=30;return p;}