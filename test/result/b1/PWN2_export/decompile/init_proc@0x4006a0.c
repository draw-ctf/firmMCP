/*
 * Function: init_proc
 * Address: 0x4006a0
 * Callers: 0x400c20
 * Callees: 0x400780
 */

void *init_proc()
{
  void *__gmon_start_; // rax

  __gmon_start_ = &__gmon_start__;
  if ( &__gmon_start__ )
    return (void *)_gmon_start__();
  return __gmon_start_;
}