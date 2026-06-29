/*
 * Function: main
 * Address: 0x133c
 * Callers: 0x10f0
 * Callees: 0x1030, 0x1040, 0x1254
 */

int __fastcall main(int argc, const char **argv, const char **envp)
{
  setbuf(_bss_start, 0);
  puts("If I gaslight you enough, you won't be able to guess my password! :)");
  check();
  return 0;
}