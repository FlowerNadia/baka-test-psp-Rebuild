extern u8 exam_subject_categories[];
u8 exam_subject_category(s32 a)
{
  s32 i = a & 255;
  if (i < 23)
  {
    s32 base = (s32) exam_subject_categories;
    return *((u8 *) ((i & 0xFFFFFFFF) + base));
  }
  else
  {
    return 0U;
  }
}
