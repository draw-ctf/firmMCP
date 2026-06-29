/*
 * Function: encrypt
 * Address: 0x4009a0
 * Callers: 0x400b28
 * Callees: 0x4006e0, 0x4006f0, 0x400740
 */

int encrypt()
{
  size_t x; // rbx
  char s[48]; // [rsp+0h] [rbp-50h] BYREF
  __int16 v3; // [rsp+30h] [rbp-20h]

  memset(s, 0, sizeof(s));
  v3 = 0;
  puts("Input your Plaintext to be encrypted");
  gets(s);
  while ( 1 )
  {
    x = (unsigned int)::x;
    if ( x >= strlen(s) )
      break;
    if ( s[::x] <= 96 || s[::x] > 122 )
    {
      if ( s[::x] <= 64 || s[::x] > 90 )
      {
        if ( s[::x] > 47 && s[::x] <= 57 )
          s[::x] ^= 0xCu;
      }
      else
      {
        s[::x] ^= 0xDu;
      }
    }
    else
    {
      s[::x] ^= 0xEu;
    }
    ++::x;
  }
  puts("Ciphertext");
  return puts(s);
}