typedef struct{f32 x,y,z,w;} V6a;typedef struct{f32 f[16];} M6a;
typedef struct{M6a m;} R6a;
M6a *vfpu_matrix4_multiply(M6a*,void*,void*);s32 vfpu_matrix4_inverse(M6a*,V6a*,M6a*);void vfpu_matrix4_identity(M6a*);void mat4_transform_point4(V6a*,V6a*,M6a*);
static inline void setv6(V6a*d,f32 x,f32 y,f32 z,f32 w){d->x=x;d->y=y;d->z=z;}
s32 UnprojectScreenPoint(void*obj,V6a*screen,void*matrix,V6a*view,V6a*out){
M6a inverse;V6a in,result;M6a m;V6a det;M6a copied;M6a returned[2];s32 ok;
vfpu_matrix4_multiply(&returned[0],matrix,(u8*)obj+0x30);copied.f[0]=returned[0].f[0];copied.f[1]=returned[0].f[1];copied.f[2]=returned[0].f[2];copied.f[3]=returned[0].f[3];copied.f[4]=returned[0].f[4];copied.f[5]=returned[0].f[5];copied.f[6]=returned[0].f[6];copied.f[7]=returned[0].f[7];copied.f[8]=returned[0].f[8];copied.f[9]=returned[0].f[9];copied.f[10]=returned[0].f[10];copied.f[11]=returned[0].f[11];copied.f[12]=returned[0].f[12];copied.f[13]=returned[0].f[13];copied.f[14]=returned[0].f[14];copied.f[15]=returned[0].f[15];m=copied;inverse=m;
if(!vfpu_matrix4_inverse(&inverse,&det,&inverse)){vfpu_matrix4_identity(&inverse);ok=0;}else{ok=1;}
if(ok){f32 sx=screen->x,sy=screen->y,vx=view->x,vy=view->y;f32 nx=(sx-vx)/view->z;in.w=1.0f;f32 vh=view->w;f32 sz=screen->z;f32 ny=(sy-vy)/vh;setv6(&in,nx*2.0f-1.0f,ny*2.0f-1.0f,sz*2.0f-1.0f,1.0f);
mat4_transform_point4(&result,&in,&inverse);
if(result.z!=0.0f){f32 rx=result.x/result.w;f32 ry=result.y/result.w;f32 rz;result.x=rx;out->x=rx;rz=result.z/result.w;result.y=ry;out->y=ry;result.z=rz;out->z=rz;return 1;}}return 0;}
