typedef struct Voice Voice;
struct Voice {struct {int pad[17];int(*get)(Voice*);}*vt;};
extern char D_0894D16C[],D_0894D138[];
extern void acs_report_error(char*);
int ACSSND_GetNumAdxt(int*p){if(!p[22]){acs_report_error(D_0894D16C);return 0;}if(p[39]==1)return 0;return p[42];}
int ACSSND_GetNextAdxt(int*p){int i;Voice*v;if(!p[22]){acs_report_error(D_0894D138);return 0;}if(p[39]==1)return 0;i=p[4]+1;if(i>=p[42])i=0;v=((Voice**)p)[i];return v->vt->get(v);}
extern void acssnd_lock(void),acssnd_unlock(void);
void acssnd_rewind_voice(volatile int*p){int *r;int *cur;acssnd_lock();r=(int*)p+2;p[4]--;if(p[4]<0)p[4]=p[42]-1;cur=r+p[4]*3;p[5]=p[4]-1;if(p[5]<0)p[5]=p[42]-1;p[3]=r[p[5]*3+4];p[2]=cur[4];acssnd_unlock();}
extern int acssvr_is_initialized(void*,void*),acssnd_is_initialized(void*),acssnd_get_ducking_role(void*);
extern void acssnd_clear_volume_offset(void*),ACSSND_ApplyAllVol(void*),acssnd_add_volume_offset(void*,int);
extern int acsvhl_is_enabled(void*),acsvhl_get_ducking_state(void*),acsvhl_get_volume_offset(void*);
void acssvr_update_sound(void**p,void*q){
if(acssvr_is_initialized(p,q)){
 if(acssnd_is_initialized(q)){
 acssnd_clear_volume_offset(q);
 while(acsvhl_is_enabled(p[16])){
 if(acsvhl_get_ducking_state(p[16]) && acssnd_get_ducking_role(q)==1)acssnd_add_volume_offset(q,acsvhl_get_volume_offset(p[16]));
 }
 ACSSND_ApplyAllVol(q);
 }
}
}