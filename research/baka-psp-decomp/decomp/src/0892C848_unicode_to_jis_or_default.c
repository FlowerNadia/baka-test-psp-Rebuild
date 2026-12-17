extern u16 *unicode_to_jis_table;
u16 unicode_to_jis_or_default(u32 a, u16 b)
{
    if (a <= 0xFFFF) {
        u16 v = unicode_to_jis_table[a];
        if (v != 0) return v;
    }
    return b;
}
