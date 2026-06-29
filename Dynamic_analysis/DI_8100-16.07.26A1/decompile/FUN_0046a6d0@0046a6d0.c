/* 
 * Function: FUN_0046a6d0 
 * Address: 0x46a6d0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x4178b0(exec_service) 
 */

void FUN_0046a6d0(undefined4 param_1)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char *pcVar5;
  char *__s2;
  char *__s1;
  int iVar6;
  char acStack_118 [4];
  char acStack_114 [4];
  char acStack_110 [4];
  char acStack_10c [4];
  char acStack_108 [4];
  char acStack_104 [2];
  char cStack_102;
  
  pcVar5 = (char *)httpd_get_parm(param_1,"enable");
  bVar1 = false;
  __s2 = (char *)httpd_get_parm(param_1,"srv_path");
  if ((pcVar5 != (char *)0x0) &&
     ((__s1 = (char *)nvram_get("shibie_fbr_check_en5"), __s1 == (char *)0x0 ||
      (iVar6 = strcmp(__s1,pcVar5), iVar6 != 0)))) {
    nvram_set("shibie_fbr_check_en5",pcVar5);
    bVar1 = true;
  }
  if ((__s2 == (char *)0x0) ||
     ((pcVar5 = (char *)nvram_get("shibie_fbr_check_path5"), pcVar5 != (char *)0x0 &&
      (iVar6 = strcmp(pcVar5,__s2), iVar6 == 0)))) {
    if (!bVar1) {
      pcVar5 = (char *)mem_malloc(0x2800);
      if (pcVar5 != (char *)0x0) {
        uVar2 = jhl_nv_get_def("shibie_fbr_check_en5");
        uVar3 = jhl_nv_get_def("shibie_fbr_check_path5");
        uVar4 = jhl_nv_get_def("shibie_fbr_modify_time");
        iVar6 = sprintf(pcVar5,"{enable:\'%s\',srv_path:\'%s\',mod_time:\'%s\'}",uVar2,uVar3,uVar4);
        httpd_cgi_ret(param_1,pcVar5,iVar6,8);
        return;
      }
      acStack_110[0] = 'm';
      acStack_110[1] = '_';
      acStack_110[2] = 'm';
      acStack_110[3] = 'a';
      cStack_102 = '\0';
      acStack_114[0] = ':';
      acStack_114[1] = '\'';
      acStack_114[2] = 'm';
      acStack_114[3] = 'e';
      acStack_10c[0] = 'l';
      acStack_10c[1] = 'l';
      acStack_10c[2] = 'o';
      acStack_10c[3] = 'c';
      acStack_108[0] = ' ';
      acStack_108[1] = 'e';
      acStack_108[2] = 'r';
      acStack_108[3] = 'r';
      acStack_118[0] = '{';
      acStack_118[1] = 'e';
      acStack_118[2] = 'r';
      acStack_118[3] = 'r';
      acStack_104[0] = '\'';
      acStack_104[1] = '}';
      httpd_cgi_ret(param_1,acStack_118,0x16,4);
      return;
    }
  }
  else {
    nvram_set("shibie_fbr_check_path5",__s2);
  }
  exec_service("shibie_fbr_check-restart");
  jhl_parm_commit_real();
                    /* WARNING: Could not recover jumptable at 0x0046a804. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  shibie_fbr_check_data(param_1);
  return;
}

