extern void aixp_start_file(s32,s32,s32);
extern void aixp_start_file_range(s32,s32,s32,s32,s32);
extern s32 aixp_create_mode1(s32,s32,s32,s32,void*);
extern s32 aixp_create(s32,s32);
extern void acs_report_error(char*);
extern char D_0894FC20[],acssbaix_method_table[];
void acssbaix_start_file(s32*p,s32 x){aixp_start_file(p[1],x,0);}
void acssbaix_start_file_range(s32*p,s32 x,s32 y,s32 z){aixp_start_file_range(p[1],x,0,y,z);}
s32 acssbaix_create_handle(s32*p,s32*q,s32 a,s32 b){s32 n=b-16;void *v=(void*)q[2];if(v)p[1]=aixp_create_mode1(q[1],a,n,n,v);else p[1]=aixp_create(q[1],q[0]);if(!p[1]){acs_report_error(D_0894FC20);return 0;}p[3]=q[1];p[2]=q[0];return 1;}
void acssbaix_reset(s32*p){if(p){p[0]=(s32)acssbaix_method_table;p[1]=0;p[2]=0;p[3]=0;}}