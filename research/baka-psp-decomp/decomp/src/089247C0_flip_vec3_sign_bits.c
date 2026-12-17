u32*flip_vec3_sign_bits(u32*a,const u32*b){u32 x=b[0],y=b[1],z=b[2];a[0]=x^0x80000000;a[1]=y^0x80000000;a[2]=z^0x80000000;return a;}
