/*
 * Function: _do_global_dtors_aux
 * Address: 0x80484c0
 * Callers: none
 * Callees: 0x8048450
 */

int _do_global_dtors_aux()
{
  int result; // eax

  if ( !completed_7209 )
  {
    result = deregister_tm_clones();
    completed_7209 = 1;
  }
  return result;
}