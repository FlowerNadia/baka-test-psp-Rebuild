extern u8 *ahx_aligned_synthesis_matrix,*ahx_aligned_synthesis_window,*D_08B24688,*D_08B2468C;extern s32 ahx_synthesis_tables_aligned;
void ahx_align_synthesis_tables(void){
    s32 p,n,n2;
    u8 *base,*s,*d,*s2,*d2,*q;
    u8 t,t2;
    if(!ahx_synthesis_tables_aligned){
        n=0x400;
        base=D_08B24688;
        p=(s32)base+31;
        p=__builtin_allegrex_ins(p,0,0,5);
        ahx_aligned_synthesis_window=(u8*)p;
        d=(u8*)p+0x400;
        s=base+0x400;
        do{
            n-=5;
            d[0]=s[0];
            d[-1]=s[-1];
            d[-2]=s[-2];
            d[-3]=s[-3];
            t=s[-4];
            s-=5;
            d[-4]=t;
            d-=5;
        }while(n>=0);
        n2=0xfff;
        base=D_08B2468C;
        q=base+31;
        q=(u8*)__builtin_allegrex_ins((u32)q,0,0,5);
        ahx_aligned_synthesis_matrix=q;
        d2=q+0xfff;
        s2=base+0xfff;
        q[0x1000]=base[0x1000];
        do{
            n2-=4;
            d2[0]=s2[0];
            d2[-1]=s2[-1];
            d2[-2]=s2[-2];
            t2=s2[-3];
            s2-=4;
            d2[-3]=t2;
            d2-=4;
        }while(n2>=0);
        ahx_synthesis_tables_aligned=1;
    }
}