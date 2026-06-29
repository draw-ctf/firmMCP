/*
 * Function: main
 * Address: 0x4011e6
 * Callers: 0x4010b0
 * Callees: 0x401070, 0x401080, 0x401196
 */

int __fastcall main(int argc, const char **argv, const char **envp)
{
  setbuf(stdin, 0);
  setbuf(stdout, 0);
  setbuf(stderr, 0);
  puts("Do you konw ret2text?");
  puts("It's a easy challenge");
  vuln();
  puts("You failed.");
  return 0;
}