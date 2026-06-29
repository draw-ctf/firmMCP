/* 
 * Function: mr_addr_update_asp 
 * Address: 0x429590 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x4178b0(exec_service) 
 */

void mr_addr_update_asp(undefined4 param_1)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  char *pcVar12;
  char *__s2;
  char *__s2_00;
  char *__s2_01;
  char *__s2_02;
  char *__s1;
  int iVar13;
  char acStack_130 [4];
  char acStack_12c [4];
  char acStack_128 [4];
  char acStack_124 [4];
  char acStack_120 [4];
  char acStack_11c [4];
  char cStack_118;
  
  pcVar12 = (char *)httpd_get_parm(param_1,"enable");
  bVar1 = false;
  __s2 = (char *)httpd_get_parm(param_1,"dianxin_path");
  __s2_00 = (char *)httpd_get_parm(param_1,"wangtong_path");
  __s2_01 = (char *)httpd_get_parm(param_1,"yidong_path");
  __s2_02 = (char *)httpd_get_parm(param_1,"jiaoyu_path");
  if ((pcVar12 != (char *)0x0) &&
     ((__s1 = (char *)nvram_get("mr_addr_update_en"), __s1 == (char *)0x0 ||
      (iVar13 = strcmp(__s1,pcVar12), iVar13 != 0)))) {
    nvram_set("mr_addr_update_en",pcVar12);
    bVar1 = true;
  }
  if ((__s2 != (char *)0x0) &&
     ((pcVar12 = (char *)nvram_get("dianxin_update_path"), pcVar12 == (char *)0x0 ||
      (iVar13 = strcmp(pcVar12,__s2), iVar13 != 0)))) {
    nvram_set("dianxin_update_path",__s2);
    bVar1 = true;
  }
  if ((__s2_00 != (char *)0x0) &&
     ((pcVar12 = (char *)nvram_get("wangtong_update_path"), pcVar12 == (char *)0x0 ||
      (iVar13 = strcmp(pcVar12,__s2_00), iVar13 != 0)))) {
    nvram_set("wangtong_update_path",__s2_00);
    bVar1 = true;
  }
  if ((__s2_01 != (char *)0x0) &&
     ((pcVar12 = (char *)nvram_get("yidong_update_path"), pcVar12 == (char *)0x0 ||
      (iVar13 = strcmp(pcVar12,__s2_01), iVar13 != 0)))) {
    nvram_set("yidong_update_path",__s2_01);
    bVar1 = true;
  }
  if ((__s2_02 == (char *)0x0) ||
     ((pcVar12 = (char *)nvram_get("jiaoyu_update_path"), pcVar12 != (char *)0x0 &&
      (iVar13 = strcmp(pcVar12,__s2_02), iVar13 == 0)))) {
    if (!bVar1) {
      pcVar12 = (char *)mem_malloc(0x400);
      if (pcVar12 == (char *)0x0) {
        acStack_130[0] = '{';
        acStack_130[1] = '\"';
        acStack_130[2] = 'e';
        acStack_130[3] = 'r';
        acStack_12c[0] = 'r';
        acStack_12c[1] = '\"';
        acStack_12c[2] = ':';
        acStack_12c[3] = '\"';
        acStack_124[0] = 'm';
        acStack_124[1] = 'a';
        acStack_124[2] = 'l';
        acStack_124[3] = 'l';
        cStack_118 = '\0';
        acStack_128[0] = 'm';
        acStack_128[1] = 'e';
        acStack_128[2] = 'm';
        acStack_128[3] = '_';
        acStack_120[0] = 'o';
        acStack_120[1] = 'c';
        acStack_120[2] = ' ';
        acStack_120[3] = 'e';
        acStack_11c[0] = 'r';
        acStack_11c[1] = 'r';
        acStack_11c[2] = '\"';
        acStack_11c[3] = '}';
        httpd_cgi_ret(param_1,acStack_130,0x18,4);
        return;
      }
      uVar2 = jhl_nv_get_def("mr_addr_update_en");
      uVar3 = jhl_nv_get_def("dianxin_update_path");
      uVar4 = jhl_nv_get_def("dianxin_modify_time");
      uVar5 = jhl_nv_get_def("wangtong_update_path");
      uVar6 = jhl_nv_get_def("wangtong_modify_time");
      uVar7 = jhl_nv_get_def("yidong_update_path");
      uVar8 = jhl_nv_get_def("yidong_modify_time");
      uVar9 = jhl_nv_get_def("jiaoyu_update_path");
      uVar10 = jhl_nv_get_def("jiaoyu_modify_time");
      uVar11 = jhl_nv_get_def("mr_addr_update_time");
      iVar13 = sprintf(pcVar12,
                       "{\"mr_addr_update\":\"%s\",\"enable\":\"%s\",\"dianxin_path\":\"%s\",\"dianxin_mod_time\":\"%s\",\"wangtong_path\":\"%s\",\"wangtong_mod_time\":\"%s\",\"yidong_path\":\"%s\",\"yidong_mod_time\":\"%s\",\"jiaoyu_path\":\"%s\",\"jiaoyu_mod_time\":\"%s\",\"update_time\":\"%s\"}"
                       ,&DAT_00584bf0,uVar2,uVar3,uVar4,uVar5,uVar6,uVar7,uVar8,uVar9,uVar10,uVar11)
      ;
      httpd_cgi_ret(param_1,pcVar12,iVar13,8);
      return;
    }
  }
  else {
    nvram_set("jiaoyu_update_path",__s2_02);
  }
  exec_service("mr_addr_update-restart");
  jhl_parm_commit_real();
                    /* WARNING: Could not recover jumptable at 0x0042981c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  mr_addr_update_data(param_1);
  return;
}

