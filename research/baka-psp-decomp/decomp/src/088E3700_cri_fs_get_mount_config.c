extern s32 D_08962E10[2][8];
extern char D_08951B04[],D_08951AF8[];
extern s32 D_08962D54;
extern void cri_report_error_code(s32,char *,s32);
extern void cri_allocator_free(s32,s32);
s32 cri_fs_set_mount_config(u32 idx,s32 *p) {
s32 t[8]={p[0],p[1],p[2],p[3],p[4],p[5],p[6],p[7]}; s32 i;
if(idx>=2) { cri_report_error_code(0,D_08951B04,-2); return -2; }
D_08962E10[idx][0]=t[0];
D_08962E10[idx][1]=t[1];
D_08962E10[idx][2]=t[2];
D_08962E10[idx][3]=t[3];
D_08962E10[idx][4]=t[4];
D_08962E10[idx][5]=t[5];
D_08962E10[idx][6]=t[6];
D_08962E10[idx][7]=t[7];
return 0;
}
s32 cri_fs_get_mount_config(u32 idx,s32 *p) {
if(idx>=2) {cri_report_error_code(0,D_08951AF8,-2); return -2;}
if(p) { p[0]=D_08962E10[idx][0];
p[1]=D_08962E10[idx][1];
p[2]=D_08962E10[idx][2];
p[3]=D_08962E10[idx][3];
p[4]=D_08962E10[idx][4];
p[5]=D_08962E10[idx][5];
p[6]=D_08962E10[idx][6];
p[7]=D_08962E10[idx][7]; }
return 0;
}
void cri_fs_free_work(s32 a) { cri_allocator_free(D_08962D54,a); }
s32 cri_fs_write_hex8(u32 n,char *p) {
s32 i=7; do {
u32 a=n&15,b,c,d; n>>=4; b=n&15; n>>=4; c=n&15; n>>=4; d=n&15;
p[i]=a<10?a+48:a+55; p[i-1]=b<10?b+48:b+55; p[i-2]=c<10?c+48:c+55; p[i-3]=d<10?d+48:d+55;
n>>=4; i-=4;
}while(i>=0);return 8;
}