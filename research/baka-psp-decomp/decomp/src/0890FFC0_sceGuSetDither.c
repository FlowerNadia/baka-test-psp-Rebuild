typedef struct {u32 a,b; u32 *cursor;} GuCtx;
extern GuCtx *D_08AE9C88;
static inline void emit(s32 cmd,s32 arg) {u32 *p=D_08AE9C88->cursor; *p++=(cmd<<24)|(arg&0xFFFFFF); D_08AE9C88->cursor=p;}
void sceGuSetDither(s32 *a) {emit(226, ((a[3]&15)<<12)|((a[2]&15)<<8)|((a[1]&15)<<4)|(a[0]&15));emit(227, ((a[7]&15)<<12)|((a[6]&15)<<8)|((a[5]&15)<<4)|(a[4]&15));emit(228, ((a[11]&15)<<12)|((a[10]&15)<<8)|((a[9]&15)<<4)|(a[8]&15));emit(229, ((a[15]&15)<<12)|((a[14]&15)<<8)|((a[13]&15)<<4)|(a[12]&15));}