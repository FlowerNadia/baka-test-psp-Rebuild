extern u32 utf16_replacement_codepoint;
void utf16_encode_advance(u16 **out, u32 c)
{
  u16 *p = *out;
  if (c > 0x10FFFFU)
  {
    goto bad;
  }
  if (((u32) (c - 0xD800U)) < 0x800U)
  {
    bad:
    c = utf16_replacement_codepoint;

  }
  if (c > 0xFFFFU)
  {
    c -= 0x10000U;
    *(p++) = (u16) ((c >> 10) + 0xD800U);
    *p = (u16) ((c & 0x3FFU) + 0xDC00U);
  }
  else
  {
    *p = (u16) c;
  }
  *out = p;
  *out = (*out) + 1;
}
