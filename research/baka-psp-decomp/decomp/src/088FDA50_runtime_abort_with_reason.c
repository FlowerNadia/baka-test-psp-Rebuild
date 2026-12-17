extern s32 libc_abort();extern s32 runtime_print_abort_reason();
void runtime_abort_with_reason(void){runtime_print_abort_reason();libc_abort();loop_1:goto loop_1;}