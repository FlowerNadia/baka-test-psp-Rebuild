s8 *libc_scan_build_scanset(s8 *tab, s8 *fmt) {
 s32 c,n,v,i;
 c=*fmt++;
 if(c=='^'){v=1;c=*fmt++;}else v=0;
 for(n=0;n<256;n++)tab[n]=v;
 if(c==0)return fmt-1;
 v=1-v;
 for(;;) {
 tab[c]=v;
 next: n=*fmt++;
 switch(n) {
 case 0: return fmt-1;
 case '-':
 n=*fmt;
 if(n==']'||n<c){c='-';break;}
 fmt++;
 do {tab[++c]=v;}while(c<n);
 goto next;
 case ']': return fmt;
 default:c=n;break;
 }
 }
}