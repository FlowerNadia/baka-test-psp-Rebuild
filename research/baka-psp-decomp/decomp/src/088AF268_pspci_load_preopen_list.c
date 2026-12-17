extern void *memset(void*,s32,u32);
extern void adx_log_mode_zero(char*,...);
extern void pspci_report_error(s32,char*);
extern s32 pspci_read_file_prefix(char*,void*);
extern void pspci_reset_preopen_table(void),pspci_close_all_files(void);
extern s32 pspci_parse_preopen_list(void*,void*,u32,s32);
extern s32 pspci_preopen_entries(void*,s32);
extern s32 pspci_preopen_table;
extern u8 pspci_file_list_buffer[];
extern char D_0894BDBC[],D_0894BDEC[],D_0894BE18[],D_0894BE40[],D_0894BE70[],D_0894BE94[];
s32 pspci_load_preopen_list(char *filename,void *out,u32 size,s32 len){
 s32 n;
 memset(pspci_file_list_buffer,0,4096);
 if(!pspci_preopen_table)pspci_reset_preopen_table();
 pspci_close_all_files();
 if(!filename)return 0;
 if(!out){adx_log_mode_zero(D_0894BDBC,0);return 0;}
 if(!size){adx_log_mode_zero(D_0894BDEC,0);return 0;}
 memset(out,0,size);
 if(!pspci_read_file_prefix(filename,pspci_file_list_buffer)){
 adx_log_mode_zero(D_0894BE18,filename);pspci_report_error(0,D_0894BE40);return 0;
 }
 n=pspci_parse_preopen_list(out,pspci_file_list_buffer,size/(len+9),len);
 if(n<0){adx_log_mode_zero(D_0894BE70);pspci_report_error(0,D_0894BE94);return 0;}
 {s32 bytes=pspci_preopen_entries(out,n)*(len+1);return (size/(len+9))*8+bytes;}
}