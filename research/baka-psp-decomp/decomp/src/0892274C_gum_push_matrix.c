typedef struct {s32 v[16];} Matrix;
typedef struct {Matrix*base,*end,*saved;} MatrixStack;
extern s32 gum_current_mode,gum_matrix_dirty_flags[];extern Matrix *gum_current_matrix;extern MatrixStack gum_matrix_stacks[];
void gum_store_matrix(Matrix*d){*d=*gum_current_matrix;}
void gum_pop_matrix(void){if(gum_current_matrix!=gum_matrix_stacks[gum_current_mode].base){gum_current_matrix--;gum_matrix_dirty_flags[gum_current_mode]=1;}}
void gum_push_matrix(void){Matrix*p=gum_current_matrix,*next=p+1;if(next<gum_matrix_stacks[gum_current_mode].end){gum_current_matrix=next;*next=*p;}}
void gum_matrix_mode(s32 n){Matrix*p;gum_matrix_stacks[gum_current_mode].saved=gum_current_matrix;p=gum_matrix_stacks[n].saved;if(p){gum_current_mode=n;gum_current_matrix=p;}}
