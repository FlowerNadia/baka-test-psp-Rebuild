typedef struct C7 C7;
typedef struct N7 N7;
struct N7 {
    N7 *next;
    u8 state;
    u8 p5[3];
    void *arg8;
    u8 pc[8];
    u16 id14;
    u8 p16[78];
    void *handle;
    C7 *owner;
    u16 id6c;
};
struct C7 {
    u8 p0[4];
    s32 a4;
    u8 p8[4];
    u8 bits;
    u8 pd[3];
    s32 a10;
    s32 a14;
    void *data;
    void *local;
    u8 p20[15];
    u8 f2f;
    u8 ready;
    u8 busy;
    u8 extra;
};
extern u16 runtime_cleanup_index;
extern N7 *runtime_exception_frame_head;
extern C7 *runtime_exception_record_head;
extern s32 runtime_exception_handler_index;
extern void *runtime_exception_catch_data;
extern void runtime_unwind_array(N7 *);
extern void runtime_handle_exception_spec_violation(void);
extern void runtime_mark_terminating_and_terminate(void);
extern void runtime_exception_run_cleanups(N7 *, u16, u16);
extern void runtime_exception_release_reference(C7 *);
extern void runtime_exception_push_guard(void);
extern void runtime_exception_pop_frame(void);
extern void libc_longjmp(void *, s32);
extern s32 runtime_exception_match_handler(void *, s32, u8, s32, s32, u8, void **, s32 *);

s32 runtime_exception_dispatch(void) {
    void *data;
    s32 check4;
    s32 check8;
    s32 result;
    void *dest;
    s32 indirect;
    C7 *c;
    N7 *n;
    N7 *selected = 0;
    s32 a4;
    s32 a10;
    s32 a14;
    u8 bits;
    u8 extra;
    void *obj;

    c = runtime_exception_record_head;
    if (!c->ready) {
        runtime_exception_push_guard();
        c = runtime_exception_record_head;
    }
    c->busy = 1;
    a4 = c->a4;
    bits = c->bits;
    a10 = c->a10;
    a14 = c->a14;
    extra = c->extra;
    obj = c->data;
    indirect = bits & 1;
    if (indirect) {
        data = *(void **)obj;
        dest = &c->local;
    } else {
        data = obj;
        dest = obj;
    }
    n = runtime_exception_frame_head;
    n = n->next;
    while (n != NULL) {
        s32 state = n->state;
        if (state == 1) {
        } else if (state == 4) {
        } else if (state == 0) {
            if (!n->owner) {
                s32 r = 1;
                if (n->handle) {
                    r = runtime_exception_match_handler(n->handle, a4, bits, a10, a14, extra, &data, &check4);
                }
                if (r) {
                    if (!selected) {
                        selected = n;
                        result = r;
                    }
                    if (n->handle) {
                        break;
                    }
                }
            }
        } else {
            if (selected) {
                n = n->next;
                continue;
            }
            if (state == 2) {
                s32 r = 0;
                if (n->arg8) {
                    r = runtime_exception_match_handler(n->arg8, a4, bits, a10, a14, extra, 0, &check8);
                }
                if (!r) {
                    selected = n;
                    break;
                }
            } else if (state == 3) {
                runtime_exception_frame_head = n;
                runtime_exception_record_head->f2f = 1; runtime_exception_pop_frame(); runtime_mark_terminating_and_terminate();
            }
        }
        n = n->next;
    }
    for (n = runtime_exception_frame_head->next; n != selected; n = n->next) {
        s32 st = n->state;
        if (st == 1) {
            runtime_exception_run_cleanups(n, runtime_cleanup_index, 65535);
            runtime_cleanup_index = n->id14;
        } else if (st == 4) {
            runtime_unwind_array(n);
        } else if (st == 0) {
            if (n->owner) {
                runtime_exception_release_reference(n->owner);
            }
        } else if (st != 2) {
            goto next_unwind;
        }
    next_unwind:;
    }
    if (!selected) {
        runtime_exception_record_head->f2f = 1; runtime_exception_pop_frame(); runtime_mark_terminating_and_terminate();
    }
    if (selected->state == 0 && selected->id6c != runtime_cleanup_index) {
        N7 *p = selected->next;
        while (p->state != 1) {
            p = p->next;
        }
        runtime_exception_run_cleanups(p, runtime_cleanup_index, selected->id6c);
        runtime_cleanup_index = selected->id6c;
    }
    {
        u8 one = 1;
        runtime_exception_frame_head->next = selected;
        c = runtime_exception_record_head;
        c->f2f = one;
    }
    if (selected->state == 0) {
        runtime_exception_handler_index = result;
        if (indirect) {
            *(void **)dest = data;
            runtime_exception_catch_data = dest;
        } else {
            runtime_exception_catch_data = data;
        }
        selected->owner = c;
        libc_longjmp((u8 *)selected + 8, 1);
    } else if (selected->state == 2) {
        runtime_exception_frame_head = runtime_exception_frame_head->next;
        runtime_handle_exception_spec_violation();
    }
    return 0;
}
