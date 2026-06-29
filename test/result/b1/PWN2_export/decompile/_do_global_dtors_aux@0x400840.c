/*
 * Function: _do_global_dtors_aux
 * Address: 0x400840
 * Callers: none
 * Callees: 0x4007c0
 */

__int64 _do_global_dtors_aux()
{
  __int64 result; // rax

  if ( !completed_7594 )
  {
    result = deregister_tm_clones();
    completed_7594 = 1;
  }
  return result;
}