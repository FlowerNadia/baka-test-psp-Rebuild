extern s32 cpk_fold_path_char(s8);
s32 cpk_compare_path_chars(s8 a,s8 b){s32 x,y;if(a==b)return 0;x=cpk_fold_path_char(a);y=cpk_fold_path_char(b);if(x==y)return 0;return y<x?1:-1;}