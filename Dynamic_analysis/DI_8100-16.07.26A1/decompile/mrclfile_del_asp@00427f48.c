/* 
 * Function: mrclfile_del_asp 
 * Address: 0x427f48 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void mrclfile_del_asp(undefined4 param_1)

{
  char *__s1;
  int iVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  undefined **ppuVar5;
  undefined4 local_750;
  undefined4 local_74c;
  undefined4 local_748;
  undefined1 local_744;
  char acStack_350 [256];
  char acStack_250 [256];
  char acStack_150 [256];
  undefined *local_50;
  undefined *local_4c;
  char *local_48;
  char *local_44;
  undefined4 local_40;
  undefined *local_38;
  char *local_34;
  undefined4 local_30;
  char *local_2c;
  char *local_28;
  undefined4 local_24;
  
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0058a5c0);
  if (__s1 != (char *)0x0) {
    ppuVar5 = &ll_ssstt;
    iVar3 = 0;
    iVar4 = 0;
    puVar2 = ll_ssstt;
    while (puVar2 != (undefined *)0x0) {
      iVar3 = iVar3 + 1;
      iVar1 = strcmp(__s1,*ppuVar5);
      if (iVar1 == 0) break;
      iVar4 = iVar3 * 8;
      ppuVar5 = &ll_ssstt + iVar3 * 2;
      puVar2 = (&ll_ssstt)[iVar3 * 2];
    }
    if (*(int *)((int)&ll_ssstt + iVar4) != 0) {
      sprintf(acStack_250,"/usr/mrc/%s.txt",__s1);
      sprintf(acStack_350,"/etc/mrcl/%s.txt",__s1);
      sprintf(acStack_150,"mrcl_%s",__s1);
      iVar3 = f_exists(acStack_250);
      if (iVar3 != 0) {
        local_50 = &DAT_00583734;
        local_4c = &DAT_00580be4;
        local_40 = 0;
        local_48 = acStack_250;
        local_44 = acStack_350;
        _eval(&local_50,0,0,0);
        local_30 = *(undefined4 *)(iVar4 + 0x5d4608);
        local_38 = &DAT_00487798;
        local_34 = "mrcl_ips";
        local_24 = 0;
        local_2c = __s1;
        local_28 = acStack_350;
        _eval(&local_38,0,0,0);
      }
      nvram_unset(acStack_150);
      jhl_parm_commit();
      local_744 = 0;
      local_750 = 0x6572227b;
      local_74c = 0x223a2274;
      local_748 = 0x7d226b6f;
      httpd_cgi_ret(param_1,&local_750,0xc,4);
      return;
    }
  }
  local_744 = 0;
  local_750 = 0x6572227b;
  local_74c = 0x223a2274;
  local_748 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_750,0xc,4);
  return;
}

