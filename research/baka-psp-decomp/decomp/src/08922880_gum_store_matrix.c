typedef struct {s32 v[16];} Matrix;
extern Matrix *gum_current_matrix;
void gum_store_matrix(Matrix*d){*d=*gum_current_matrix;}