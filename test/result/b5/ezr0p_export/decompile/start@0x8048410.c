/*
 * Function: start
 * Address: 0x8048410
 * Callers: none
 * Callees: 0x80483e0
 */

// positive sp value has been detected, the output may be wrong!
void __usercall __noreturn start(int stack_end__1@<eax>, void (*rtld_fini)(void)@<edx>)
{
  int argc; // esi
  int stack_end_; // [esp-4h] [ebp-4h] BYREF
  char *ubp_av_; // [esp+0h] [ebp+0h] BYREF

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