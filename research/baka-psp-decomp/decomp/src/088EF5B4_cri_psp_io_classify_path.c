s32 cri_psp_io_classify_path(s8 *s, s32 *out) {
 if(s[0]=='u') { if(s[1]=='m' && s[2]=='d') { *out=0; return 0; } }
 else if(s[0]=='d') { if(s[1]=='i' && s[2]=='s' && s[3]=='c') { *out=0; return 0; } }
 else if(s[0]=='h') { if(s[1]=='o' && s[2]=='s' && s[3]=='t') { *out=1; return 0; } }
 else if(s[0]=='m') { if(s[1]=='s') { *out=2; return 0; } }
 *out=-1; return -1;
}