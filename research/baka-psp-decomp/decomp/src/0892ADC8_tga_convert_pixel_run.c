void tga_convert_pixel_run(u8*d,u8*s,s32 n,s32 bpp,u8 repeat){s32 step=repeat?0:bpp;switch(bpp){
case 1:if(n>0)do{u8 v=*s;--n;s+=step;*d++=v;}while(n!=0);break;
case 2:{u16*p=(u16*)d;if(n>0)do{u32 v=(s[1]<<8)|s[0];--n;u32 r=v&~0x7C1F;u32 blue=__builtin_allegrex_ext(v,10,5);v&=31;r|=blue;v<<=10;r|=v;r|=~0x7FFF;*p++=r;s+=step;}while(n!=0);break;}
case 3:if(n>0)do{--n;d[0]=s[2];d[1]=s[1];u8 v=s[0];d[3]=255;s+=step;d[2]=v;d+=4;}while(n!=0);break;
case 4:if(n>0)do{--n;d[0]=s[2];d[1]=s[1];d[2]=s[0];u8 v=s[3];s+=step;d[3]=v;d+=4;}while(n!=0);break;
}}