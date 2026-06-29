/* 
 * Function: thd_update_asp 
 * Address: 0x4510b8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x4178b0(exec_service) 
 */

void thd_update_asp(undefined4 param_1)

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
  char acStack_104 [4];
  char cStack_100;
  
  pcVar5 = (char *)httpd_get_parm(param_1,"enable");
  bVar1 = false;
  __s2 = (char *)httpd_get_parm(param_1,"srv_path");
  if ((pcVar5 != (char *)0x0) &&
     ((__s1 = (char *)nvram_get("thd_update_en"), __s1 == (char *)0x0 ||
      (iVar6 = strcmp(__s1,pcVar5), iVar6 != 0)))) {
    nvram_set("thd_update_en",pcVar5);
    bVar1 = true;
  }
  if ((__s2 == (char *)0x0) ||
     ((pcVar5 = (char *)nvram_get("thd_update_path"), pcVar5 != (char *)0x0 &&
      (iVar6 = strcmp(pcVar5,__s2), iVar6 == 0)))) {
    if (!bVar1) {
      pcVar5 = (char *)mem_malloc(0x2800);
      if (pcVar5 != (char *)0x0) {
        uVar2 = jhl_nv_get_def("thd_update_en");
        uVar3 = jhl_nv_get_def("thd_update_path");
        uVar4 = jhl_nv_get_def("thd_modify_time");
        iVar6 = sprintf(pcVar5,"{\"enable\":\"%s\",\"srv_path\":\"%s\",\"mod_time\":\"%s\"}",uVar2,
                        uVar3,uVar4);
        httpd_cgi_ret(param_1,pcVar5,iVar6,8);
        return;
      }
      acStack_110[0] = 'm';
      acStack_110[1] = 'e';
      acStack_110[2] = 'm';
      acStack_110[3] = '_';
      cStack_100 = '\0';
      acStack_114[0] = 'r';
      acStack_114[1] = '\"';
      acStack_114[2] = ':';
      acStack_114[3] = '\"';
      acStack_10c[0] = 'm';
      acStack_10c[1] = 'a';
      acStack_10c[2] = 'l';
      acStack_10c[3] = 'l';
      acStack_108[0] = 'o';
      acStack_108[1] = 'c';
      acStack_108[2] = ' ';
      acStack_108[3] = 'e';
      acStack_118[0] = '{';
      acStack_118[1] = '\"';
      acStack_118[2] = 'e';
      acStack_118[3] = 'r';
      acStack_104[0] = 'r';
      acStack_104[1] = 'r';
      acStack_104[2] = '\"';
      acStack_104[3] = '}';
      httpd_cgi_ret(param_1,acStack_118,0x18,4);
      return;
    }
  }
  else {
    nvram_set("thd_update_path",__s2);
  }
  nvram_unset("thd_modify_time");
  exec_service("thd_update-restart");
  jhl_parm_commit_real();
                    /* WARNING: Could not recover jumptable at 0x00451200. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  thd_update_data(param_1);
  return;
}

