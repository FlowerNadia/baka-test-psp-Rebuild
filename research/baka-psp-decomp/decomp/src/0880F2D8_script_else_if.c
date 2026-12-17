typedef struct {s32 unk0;u16*pc;u8 pad[4];u8 active,padD,flag,padF;u8 pad10[16];u8 marks[1];} Script;
extern Script dialogue_script_state;extern s32 script_eval_branch_conditions(u16*,u16*);
static inline volatile u16* find_script(u16 code,volatile u16*scan,s32 id){for(;;){scan++;dialogue_script_state.pc=(u16*)scan;if(scan[0]!=code)continue;if(scan[1]==id)break;}return scan+2;}
void script_else_if(void){
    u16 n;
    u16 id;
    volatile u16 *p;
    s32 result;

    dialogue_script_state.active = 1;
    dialogue_script_state.flag = 0;
    id = dialogue_script_state.pc[1];
    p = dialogue_script_state.pc;
    if (dialogue_script_state.marks[id]) {
        dialogue_script_state.pc = (u16 *)find_script(0xFFDB, p, id);
        return;
    }
    result = script_eval_branch_conditions((u16 *)p + 1, &n);
    {
        u32 off = n * 2;
        u16 *pc = dialogue_script_state.pc;
        if (result != 0xFFFF) {
            dialogue_script_state.pc = (u16 *)((u32)pc + off);
            dialogue_script_state.marks[id] = 1;
        } else {
            u16 *next = (u16 *)((u32)pc + off);
            dialogue_script_state.marks[id] = 0;
            dialogue_script_state.pc = next;
            p = next;
            for (;;) {
                s32 op;
                p++;
                op = p[0];
                dialogue_script_state.pc = (u16 *)p;
                switch (op) {
                    case 0xFFDD:
                        if (p[1] == id) return;
                        break;
                    case 0xFFDB:
                    case 0xFFDC:
                        if (p[1] == id) {
                            dialogue_script_state.pc = (u16 *)(p + 2);
                            return;
                        }
                        break;
                }
            }
        }
    }
}