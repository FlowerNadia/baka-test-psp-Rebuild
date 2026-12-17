extern int gzip_parse_header(int,int,int*,int*,int,int);
int gzip_get_original_name(int a){int v;return gzip_parse_header(a,0,&v,0,0,0)<0?0:v;}