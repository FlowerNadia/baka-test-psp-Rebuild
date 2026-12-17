typedef struct {u8 state,pad[2],step;} AsyncSequence;
extern AsyncSequence boot_sequence_state;
void reset_async_sequence(void){boot_sequence_state.state=0;boot_sequence_state.step=0;}