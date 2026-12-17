extern s32 cri_utf_table_header_size(void);
s32 cri_utf_peek_column_count(const u8 *p,u32 n){s32 off=cri_utf_table_header_size();p+=off;off+=2;if(n<(u32)off)return 0;return (p[0]<<8)|p[1];}