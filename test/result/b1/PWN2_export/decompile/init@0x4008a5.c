/*
 * Function: init
 * Address: 0x4008a5
 * Callers: 0x400b28
 * Callees: 0x400700, 0x400730, 0x400760
 */

unsigned int init()
{
  setvbuf(_bss_start, 0, 2, 0);
  setvbuf(stdin, 0, 2, 0);
  setvbuf(stderr, 0, 2, 0);
  signal(14, (__sighandler_t)handler);
  return alarm(0x3Cu);
}