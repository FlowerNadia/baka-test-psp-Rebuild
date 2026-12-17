typedef struct{void(*fn)(void*);void*arg;} CB;extern CB D_08AE57C8;extern volatile s32 D_08AE57BC;extern volatile s32 D_08AE57C0;
static inline void notify(s32 code){if(D_08AE57C8.fn){D_08AE57C8.fn(D_08AE57C8.arg);if(D_08AE57BC==0)D_08AE57C0=code;D_08AE57BC++;}}
void svm_lock_type_1000(void){notify(1000);}