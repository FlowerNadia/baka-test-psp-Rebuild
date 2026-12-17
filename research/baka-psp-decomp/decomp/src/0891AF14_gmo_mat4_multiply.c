typedef struct {f32 m[4][4];} Matrix;
Matrix *gmo_mat4_multiply(Matrix *d, Matrix *a, Matrix *b){
Matrix temp; s32 i; f32 (*out)[4]; f32 (*row)[4]=b->m;
if(a==d){temp=*a;a=&temp;}out=d->m;
for(i=3;i>=0;i--){
f32 x=a->m[0][0]*row[0][0]+a->m[1][0]*row[0][1]+a->m[2][0]*row[0][2]+a->m[3][0]*row[0][3];
f32 y=a->m[0][1]*row[0][0]+a->m[1][1]*row[0][1]+a->m[2][1]*row[0][2]+a->m[3][1]*row[0][3];
f32 z=a->m[0][2]*row[0][0]+a->m[1][2]*row[0][1]+a->m[2][2]*row[0][2]+a->m[3][2]*row[0][3];
f32 w=a->m[0][3]*row[0][0]+a->m[1][3]*row[0][1]+a->m[2][3]*row[0][2]+a->m[3][3]*row[0][3];
out[0][0]=x;out[0][1]=y;out[0][2]=z;out[0][3]=w;row++;out++;
}return d;}