extern char pspci_file_pool[];
char *pspci_find_free_handle(void)
{
    char *r = 0;
    s32 i;
    for (i = 0; i < 40; i++) {
        if (pspci_file_pool[i * 128] == 0)
            r = &pspci_file_pool[i * 128];
    }
    return r;
}
