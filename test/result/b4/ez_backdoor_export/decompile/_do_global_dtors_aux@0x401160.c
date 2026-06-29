/*
 * Function: _do_global_dtors_aux
 * Address: 0x401160
 * Callers: none
 * Callees: 0x4010f0
 */

void *_do_global_dtors_aux()
{
  void *result; // rax

  if ( !completed_8061 )
  {
    result = deregister_tm_clones();
    completed_8061 = 1;
  }
  return result;
}