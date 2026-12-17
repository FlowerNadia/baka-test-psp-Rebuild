typedef struct { s8 state; u8 rest[663]; } Item3;
extern Item3 aixp_players[4];
extern s32 aixp_refcount, aixp_main_server_slot;
extern char D_0894E828[];
extern void aixp_destroy_impl(Item3 *);
extern void memset(void *, s32, s32);
extern void SVM_DelCbSvr(s32, s32);
extern void aix_demux_pool_finish(void);
extern void ADXT_Finish(void);
extern void svm_report_error(char *);

void aixp_finish(void) {
    Item3 *p;
    if (--aixp_refcount == 0) {
        for (int once = 0; once < 1; once++) {
            p = aixp_players;
            { Item3 *q = p; if (q->state == 1) aixp_destroy_impl(q); }
            { Item3 *q = p + 1; if (q->state == 1) aixp_destroy_impl(q); }
            { Item3 *q = p + 2; if (q->state == 1) aixp_destroy_impl(q); }
            { Item3 *q = p + 3; if (q->state == 1) aixp_destroy_impl(q); }
        }
        memset(aixp_players, 0, 0xa60);
        SVM_DelCbSvr(2, 0);
        SVM_DelCbSvr(5, aixp_main_server_slot);
        aix_demux_pool_finish();
        ADXT_Finish();
        for (int once2 = 0; once2 < 1; once2++) {
            Item3 *base = aixp_players;
            { Item3 *q = aixp_players; if (q->state) { svm_report_error(D_0894E828); aixp_destroy_impl(q); } }
            p = base + 1;
            { Item3 *q = p; if (base[1].state) { svm_report_error(D_0894E828); aixp_destroy_impl(q); } }
            p = base + 2;
            { Item3 *q = p; if (q->state) { svm_report_error(D_0894E828); aixp_destroy_impl(q); } }
            p = base + 3;
            { Item3 *q = p; if (q->state) { svm_report_error(D_0894E828); aixp_destroy_impl(q); } }
        }
    }
}
