typedef struct Record32 { s32 a,b,c,d,e,f,g,h; } Record32;
extern volatile Record32 D_08962E10[];
extern char D_08951B04[];
extern void cri_report_error_code(s32,char *,s32);
s32 cri_fs_set_mount_config(u32 idx,Record32 *p) {
Record32 temp=*p;
if(idx>=2) { cri_report_error_code(0,D_08951B04,-2); return -2; }
D_08962E10[idx].a=temp.a;
D_08962E10[idx].b=temp.b;
D_08962E10[idx].c=temp.c;
D_08962E10[idx].d=temp.d;
D_08962E10[idx].e=temp.e;
D_08962E10[idx].f=temp.f;
D_08962E10[idx].g=temp.g;
D_08962E10[idx].h=temp.h;
return 0;}