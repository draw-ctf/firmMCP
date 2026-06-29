/*
 * Function: __int64
 * Address: 0x1000
 * Callers: 0x1380
 * Callees: 0x4108
 */

__int64 (**init_proc())(void)
{
  __int64 (**__gmon_start_)(void); // rax

  __gmon_start_ = &_gmon_start__;
  if ( &_gmon_start__ )
    return (__int64 (**)(void))_gmon_start__();
  return __gmon_start_;
}