/*
 * Function: start
 * Address: 0x400790
 * Callers: none
 * Callees: 0x400710
 */

// positive sp value has been detected, the output may be wrong!
void __fastcall __noreturn start(__int64 a1, __int64 a2, void (*rtld_fini)(void))
{
  __int64 stack_end__1; // rax
  int argc; // esi
  __int64 stack_end_; // [rsp-8h] [rbp-8h] BYREF
  char *ubp_av_; // [rsp+0h] [rbp+0h] BYREF

  argc = stack_end_;
  stack_end_ = stack_end__1;
  __libc_start_main(
    (int (*)(int, char **, char **))main,
    argc,
    &ubp_av_,
    _libc_csu_init,
    _libc_csu_fini,
    rtld_fini,
    &stack_end_);
  __halt();
}