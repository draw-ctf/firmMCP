/*
 * Function: handler
 * Address: 0x400886
 * Callers: 0x4008a5
 * Callees: 0x4006d0, 0x4006e0
 */

void __noreturn handler()
{
  puts("Timeout");
  _exit(1);
}