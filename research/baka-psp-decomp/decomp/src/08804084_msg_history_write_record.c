typedef struct {
    u16 a, b, c;
    u8 d, e;
    u16 f;
    u8 g, h;
} Rec;

typedef struct {
    u8 pad[0x5E4];
    Rec r[40];
    u8 index;
    u8 previous;
} State;

typedef struct {
    u8 pad[0x184];
    u16 a;
    u8 b;
    u8 pad2[0x18D];
    u8 c;
} Other;

extern State scenario_session;
extern Other dialogue_script_state;

void msg_history_write_record(u16 a, u16 b, u16 c, u8 d, u8 e) {
    u8 idx = scenario_session.previous;
    scenario_session.r[idx].a = a;
    scenario_session.r[idx].b = b;
    scenario_session.r[idx].c = c;
    scenario_session.r[idx].g = dialogue_script_state.b;
    scenario_session.r[idx].d = d;
    scenario_session.r[idx].e = e;
    scenario_session.r[idx].f = dialogue_script_state.a;
    scenario_session.r[idx].h = dialogue_script_state.c;
}
