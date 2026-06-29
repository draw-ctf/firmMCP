/*
 * Function: __int64
 * Address: 0x4004f0
 * Callers: 0x4006e0
 * Callees: 0x601090
 */

__int64 (**init_proc())(void)
{
  __int64 (**__gmon_start_)(void); // rax

  __gmon_start_ = &_gmon_start__;
  if ( &_gmon_start__ )
    return (__int64 (**)(void))_gmon_start__();
  return __gmon_start_;
}