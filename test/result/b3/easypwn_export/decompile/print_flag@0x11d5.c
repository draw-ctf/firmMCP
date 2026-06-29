/*
 * Function: print_flag
 * Address: 0x11d5
 * Callers: 0x1254
 * Callees: 0x1030, 0x1060, 0x1080, 0x10c0
 */

int print_flag()
{
  char s[264]; // [rsp+0h] [rbp-110h] BYREF
  FILE *stream; // [rsp+108h] [rbp-8h]

  stream = fopen("flag.txt", "r");
  if ( !stream )
    return puts("Cannot read flag.txt.");
  fgets(s, 256, stream);
  s[strcspn(s, "\n")] = 0;
  return puts(s);
}