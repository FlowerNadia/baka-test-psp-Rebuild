typedef struct{void*a,*b;f32*matrix;} MatrixRecord;
typedef struct{s32 mode;f32*current;MatrixRecord records[4];s32 dirty[4];} MatrixSave;
extern s32 gum_current_mode;extern f32 *gum_current_matrix;extern MatrixRecord gum_matrix_stacks[4];extern s32 gum_matrix_dirty_flags[4];
void gum_restore_context(MatrixSave*in){s32 i;gum_current_mode=in->mode;gum_current_matrix=in->current;for(i=0;i<4;i++){gum_matrix_stacks[i].a=in->records[i].a;gum_matrix_stacks[i].b=in->records[i].b;gum_matrix_stacks[i].matrix=in->records[i].matrix;gum_matrix_dirty_flags[i]=in->dirty[i];}}
