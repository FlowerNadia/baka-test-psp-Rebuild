extern u32 psp_write_mapped_fd(s32,s8*,s32);
extern s32 libc_printf_fd_count;
extern s8 *libc_printf_fd_cursor;
extern s8 libc_printf_fd_buffer[128];
u32 libc_printf_buffered_fd_write(s32 a,s8 *p,u32 n,s32 mode) {
 u32 i,r; s32 count;
 if(mode==1) { r=psp_write_mapped_fd(a,libc_printf_fd_buffer,libc_printf_fd_count);libc_printf_fd_count=0;libc_printf_fd_cursor=libc_printf_fd_buffer;return r; }
 for(i=0;i<n;i++){
 *libc_printf_fd_cursor=p[i];libc_printf_fd_cursor++;
 count=libc_printf_fd_count+1; libc_printf_fd_count=count; if(count>=128){r=psp_write_mapped_fd(a,libc_printf_fd_buffer,count);libc_printf_fd_cursor=libc_printf_fd_buffer;libc_printf_fd_count=0;if(!r)return 0;}
 }return i;
}