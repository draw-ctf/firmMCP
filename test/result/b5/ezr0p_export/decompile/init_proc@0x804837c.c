/*
 * Function: init_proc
 * Address: 0x804837c
 * Callers: 0x80485f0
 * Callees: 0x8048400, 0x8048440
 */

void *init_proc()
{
  void *__gmon_start_; // eax

  __gmon_start_ = &__gmon_start__;
  if ( &__gmon_start__ )
    return (void *)_gmon_start__();
  return __gmon_start_;
}