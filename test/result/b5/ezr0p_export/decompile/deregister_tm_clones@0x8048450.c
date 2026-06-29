/*
 * Function: deregister_tm_clones
 * Address: 0x8048450
 * Callers: 0x80484c0
 * Callees: none
 */

int deregister_tm_clones()
{
  int result; // eax

  result = &unk_804A02B - &_bss_start;
  if ( (unsigned int)(&unk_804A02B - &_bss_start) > 6 )
    return 0;
  return result;
}