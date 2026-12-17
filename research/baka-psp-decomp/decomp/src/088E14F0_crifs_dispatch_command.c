extern s32 crifs_command_200_zero(void *);
extern s32 crifs_get_sectors_read_or_zero(void *);
extern s32 crifs_get_path_size_high(void *);
extern s32 crifs_get_path_size_low(void *);
extern s32 crifs_get_file_size64(void *);
extern s32 crifs_get_file_size_high(void *);
extern s32 crifs_get_file_size_low(void *);
extern s32 crifs_enable_read_service(void *);
extern s32 crifs_poll_open_size(void *);
extern s32 crifs_request_loader_close(void *,s32);
s32 crifs_dispatch_command(void *obj,s32 cmd) { s32 r; switch(cmd) {
case 200: r=crifs_command_200_zero(obj); break;
case 201: r=crifs_get_sectors_read_or_zero(obj); break;
case 202: r=crifs_get_path_size_high(obj); break;
case 203: r=crifs_get_path_size_low(obj); break;
case 300: r=crifs_get_file_size64(obj); break;
case 301: r=crifs_get_file_size_high(obj); break;
case 302: r=crifs_get_file_size_low(obj); break;
case 501: r=crifs_enable_read_service(obj); break;
case 600: r=crifs_poll_open_size(obj); break;
case 400:r=0;break;
case 601:r=crifs_request_loader_close(obj,0);break;
default:r=-1;break;
} return r; }