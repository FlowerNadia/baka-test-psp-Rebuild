/* identical to libc_printf_buffered_fd_write (matched), with its names changed by decompdecomp */
extern u32 psp_write_mapped_fd(s32,s8*,s32);
extern s32 libc_iprintf_fd_count;
extern s8 *libc_iprintf_fd_cursor;
extern s8 libc_iprintf_fd_buffer[128];
u32 libc_iprintf_buffered_fd_write(s32 a,s8 *p,u32 n,s32 mode) {
 u32 i,r; s32 count;
 if(mode==1) { r=psp_write_mapped_fd(a,libc_iprintf_fd_buffer,libc_iprintf_fd_count);libc_iprintf_fd_count=0;libc_iprintf_fd_cursor=libc_iprintf_fd_buffer;return r; }
 for(i=0;i<n;i++){
 *libc_iprintf_fd_cursor=p[i];libc_iprintf_fd_cursor++;
 count=libc_iprintf_fd_count+1; libc_iprintf_fd_count=count; if(count>=128){r=psp_write_mapped_fd(a,libc_iprintf_fd_buffer,count);libc_iprintf_fd_cursor=libc_iprintf_fd_buffer;libc_iprintf_fd_count=0;if(!r)return 0;}
 }return i;
}