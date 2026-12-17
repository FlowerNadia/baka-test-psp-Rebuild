extern void aixp_enter_noop(void),aixp_leave_noop(void),aixp_lock(void),aixp_unlock(void),aixp_report_error(const char*);
extern void adxt_SetOutVol(s32,s32);
extern char D_0894ECA4[];
typedef struct { s32 off[1]; } Ch;
typedef struct { s8 pad[3]; s8 n; s32 pad4[3]; s32 h[(0x1F0-0x10)/4]; s32 vol; } Adxm;
void aixp_set_master_volume(Adxm *p, s32 v){
    s32 i;
    aixp_enter_noop();
    aixp_lock();
    if (p == 0) {
        aixp_report_error(D_0894ECA4);
    } else {
        p->vol = v;
        for (i = 0; i < p->n; i++) {
            volatile s32 *q = (volatile s32 *)((u8 *)p + 4);
            adxt_SetOutVol(((volatile s32 *)p)[i + 4], p->vol + q[i + 0x7C]);
        }
    }
    aixp_unlock();
    aixp_leave_noop();
}