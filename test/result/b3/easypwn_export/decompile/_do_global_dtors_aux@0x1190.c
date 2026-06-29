/*
 * Function: _do_global_dtors_aux
 * Address: 0x1190
 * Callers: none
 * Callees: 0x10e0, 0x1120
 */

FILE **_do_global_dtors_aux()
{
  FILE **result; // rax

  if ( !completed_0 )
  {
    if ( &__cxa_finalize )
      _cxa_finalize(_dso_handle);
    result = deregister_tm_clones();
    completed_0 = 1;
  }
  return result;
}