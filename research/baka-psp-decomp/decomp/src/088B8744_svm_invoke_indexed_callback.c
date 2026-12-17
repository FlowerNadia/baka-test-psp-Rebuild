typedef struct {void(*fn)(s32);s32 arg;} CB;
extern CB D_08AE5A18[8];
void svm_invoke_indexed_callback(s32 i){if(D_08AE5A18[i].fn)D_08AE5A18[i].fn(*(s32*)((char*)D_08AE5A18+i*8+4));}
