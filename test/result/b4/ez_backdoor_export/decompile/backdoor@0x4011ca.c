/*
 * Function: backdoor
 * Address: 0x4011ca
 * Callers: none
 * Callees: 0x401090
 */

int backdoor()
{
  return system("/bin/sh");
}