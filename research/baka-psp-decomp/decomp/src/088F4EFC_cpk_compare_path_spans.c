s32 cpk_compare_path_chars(s8,s8);
s32 cpk_compare_path_spans(s8*a,s32 n,s8*b,s32 m){
    s32 i,r=-2,t;
    s8 *p,*q;
    if(n!=m)return -2;
    do {
        i=0;
        if(n<=0)goto zero;
        t=n&3;
        if(__builtin_expect(n>=2,0))goto rem;
        goto one;
advance:
        i++;
one:
        r=cpk_compare_path_chars(a[i],b[i]);
        if(r)break;
        i++;
        t=(i<n);
        if(!t)goto zero;
loop:
        q=(s8*)((u32)i+(u32)b);
        p=(s8*)((u32)i+(u32)a);
        do{
            i+=4;
            r=cpk_compare_path_chars(p[0],q[0]);if(r)goto done;
            r=cpk_compare_path_chars(p[1],q[1]);if(r)goto done;
            r=cpk_compare_path_chars(p[2],q[2]);if(r)goto done;
            r=cpk_compare_path_chars(p[3],q[3]);p+=4;q+=4;if(r)goto done;
        }while(i<n);
zero:
        r=0;
        break;
rem:
        if(t==0)goto loop;
        if(t<2)goto one;
        if(t<3)goto two;
        r=cpk_compare_path_chars(a[i],b[i]);
        if(__builtin_expect(r!=0,1))break;
        i++;
two:
        r=cpk_compare_path_chars(a[i],b[i]);
        if(__builtin_expect(r!=0,1))break;
        goto advance;
    } while (0);
done:
    return r;
}
