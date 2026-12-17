#define F(p,t,o) (*(t*)((char*)(p)+(o)))
typedef struct {
    u16 cur;
    u16 saved;
} Slot;

typedef struct {
    u8 pad00[0x60];
    Slot slots[16];
} SaveData;

typedef struct {
    s32 pad;
    u8 *script;
    u8 pad8[4];
    u8 state;
    u8 padD;
    u8 flag;
} VM;

extern VM dialogue_script_state;
extern SaveData scenario_session;
extern s32 script_test_local_flag(u16);
extern s32 slot_prepare_and_show(s32, u16, u16);

static inline void set_slot_inner(Slot *s, u16 val) {
    s->cur = val;
    if (val < 105) {
        s->saved = val;
    }
}

static inline void set_slot(u8 slot, u16 val) {
    set_slot_inner(&scenario_session.slots[slot], val);
}

void script_select_by_three_flags(u8 a) {
    s32 x, y, index;
    dialogue_script_state.state = 0;
    dialogue_script_state.flag = 0;
    x = script_test_local_flag(F(dialogue_script_state.script, u16, 2));
    y = script_test_local_flag(F(dialogue_script_state.script, u16, 4));
    index = (x * 4 + (y << 1) + script_test_local_flag(F(dialogue_script_state.script, u16, 6))) * 2;
    if (a || slot_prepare_and_show(1, F(dialogue_script_state.script + 8 + index, u16, 0), F(dialogue_script_state.script, u16, 0x18))) {
        set_slot(1, F(dialogue_script_state.script + 8 + index, u16, 0));
        dialogue_script_state.state = 0;
        dialogue_script_state.script += 0x1A;
    }
}