extern s32 adxstmf_get_size_bytes(void *);

void movie_reader_get_byte_size(void *arg0, s32 *arg1) {
    *arg1 = adxstmf_get_size_bytes(arg0);
}
