/*
 * Function: init_func
 * Address: 0x804850b
 * Callers: 0x80485bb
 * Callees: 0x80483f0
 */

int init_func()
{
  setvbuf(stdin, 0, 2, 0);
  setvbuf(stdout, 0, 2, 0);
  setvbuf(stderr, 0, 2, 0);
  return 0;
}