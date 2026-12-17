typedef struct {s8 state,p1,count,p3;u8 p4[8];u32 saved[2];u8 p14[0x18];u32 buf,size;u8 p34[0x14];void *idx;u32 p4c;} Obj;
extern Obj pspm_players[];
extern s32 D_08B1AC98, D_08B1AC9C, D_08B1ACA0;
extern char D_0894C114[];
void pspm_assign_buffer_slots(s32, s32, s32);
void pspm_destroy_player(Obj *);
void pspm_create_player(void *, s32, u32 *);
void libc_printf(char *, ...);
void PSPM_ReinitSj(s32 n, s32 a, s32 b)
{
    s32 i;
    D_08B1AC98 = a;
    D_08B1AC9C = b;
    D_08B1ACA0 = n;
    pspm_assign_buffer_slots(n, a, b);
    for (i = 0; i < n; i++) {
        Obj *p = &pspm_players[i];
        if (p->state == 1) {
            u32 saved[2];
            void *idx;
            s32 count;
            saved[0] = p->saved[0];
            saved[1] = p->saved[1];
            idx = p->idx;
            count = p->count;
            pspm_destroy_player(p);
            pspm_create_player(idx, count, saved);
            libc_printf(D_0894C114, p->buf, p->size);
        }
    }
}
