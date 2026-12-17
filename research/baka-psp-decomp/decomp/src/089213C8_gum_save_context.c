typedef struct {f32 *a,*b,*matrix;} MatrixRecord;
typedef struct {s32 mode;f32*current;MatrixRecord records[4];s32 dirty[4];} MatrixSave;
extern s32 gum_current_mode;extern f32 *gum_current_matrix;extern MatrixRecord gum_matrix_stacks[4];extern s32 gum_matrix_dirty_flags[4];
void gum_save_context(MatrixSave*out){s32 i;out->mode=gum_current_mode;out->current=gum_current_matrix;for(i=0;i<4;i++){out->records[i].a=gum_matrix_stacks[i].a;out->records[i].b=gum_matrix_stacks[i].b;out->records[i].matrix=gum_matrix_stacks[i].matrix;out->dirty[i]=gum_matrix_dirty_flags[i];}}