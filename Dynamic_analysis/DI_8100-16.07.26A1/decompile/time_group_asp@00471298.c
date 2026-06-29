/* 
 * Function: time_group_asp 
 * Address: 0x471298 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x471190(time_group_data) 
 */

void time_group_asp(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  char *__s1;
  int iVar4;
  undefined4 uVar5;
  char acStack_32030 [8];
  char acStack_32028 [4];
  uint uStack_32024;
  uint uStack_32020;
  char acStack_19030 [102400];
  int local_30;
  char *local_2c;
  
  iVar2 = httpd_get_parm(param_1,"name");
  bVar1 = false;
  pcVar3 = (char *)httpd_get_parm(param_1,"mem");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     (((iVar4 = strcmp(__s1,"add"), iVar4 != 0 && (iVar4 = strcmp(__s1,"mod"), iVar4 != 0)) &&
      (iVar4 = strcmp(__s1,"del"), iVar4 != 0)))) {
    uVar5 = 0xf;
    uStack_32024._0_1_ = 't';
    uStack_32024._1_1_ = '\'';
    uStack_32024._2_1_ = '}';
    uStack_32024._3_1_ = '\0';
    acStack_32030[4] = ':';
    acStack_32030[5] = '\'';
    acStack_32030[6] = 'n';
    acStack_32030[7] = 'o';
    acStack_32028[0] = 't';
    acStack_32028[1] = ' ';
    acStack_32028[2] = 'o';
    acStack_32028[3] = 'p';
  }
  else {
    if (iVar2 != 0) {
      local_30 = iVar2;
      iVar4 = strcmp(__s1,"del");
      if (iVar4 == 0) {
        iVar4 = set_group_to_kernel("time_group",__s1,&local_30);
        if (iVar4 < 0) {
          uVar5 = 0xc;
          acStack_32030[4] = ':';
          acStack_32030[5] = '\'';
          acStack_32030[6] = 'u';
          acStack_32030[7] = 's';
          acStack_32028[0] = 'e';
          acStack_32028[1] = 'd';
          acStack_32028[2] = '\'';
          acStack_32028[3] = '}';
          uStack_32024 = uStack_32024 & 0xffffff00;
          goto LAB_0047157c;
        }
        jhl_parm_get("time_group",acStack_32030,0x19000);
        iVar2 = nvparm_del_str(acStack_32030,0x3c,4,iVar2,0x7c,0,acStack_19030);
        if (iVar2 != 0) {
          jhl_parm_set("time_group",acStack_19030);
          jhl_parm_commit();
          time_group_data(param_1);
          return;
        }
      }
      else {
        iVar4 = strcmp(__s1,"add");
        if ((iVar4 == 0) || (iVar4 = strcmp(__s1,"mod"), iVar4 == 0)) {
          if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
            pcVar3 = "OFF";
          }
          local_2c = pcVar3;
          iVar4 = set_group_to_kernel("time_group",__s1,&local_30);
          if (iVar4 < 0) {
            uVar5 = 0x15;
            acStack_32030[4] = ':';
            acStack_32030[5] = '\'';
            acStack_32030[6] = 'a';
            acStack_32030[7] = 'd';
            acStack_32028[0] = 'd';
            acStack_32028[1] = '/';
            acStack_32028[2] = 'm';
            acStack_32028[3] = 'o';
            uStack_32024._0_1_ = 'd';
            uStack_32024._1_1_ = ' ';
            uStack_32024._2_1_ = 'e';
            uStack_32024._3_1_ = 'r';
            uStack_32020._0_1_ = 'r';
            uStack_32020._1_1_ = 'o';
            uStack_32020._2_1_ = 'r';
            uStack_32020._3_1_ = '\'';
            goto LAB_0047157c;
          }
          iVar4 = strcmp(__s1,"mod");
          if (iVar4 == 0) {
            jhl_parm_get("time_group",acStack_32030,0x19000);
            iVar2 = nvparm_del_str(acStack_32030,0x3c,4,iVar2,0x7c,0,acStack_19030);
            bVar1 = iVar2 != 0;
          }
          sprintf(acStack_32030,"%s|%s<",local_30,local_2c);
          if (bVar1) {
            strcat(acStack_19030,acStack_32030);
          }
          else {
            jhl_parm_get("time_group",acStack_19030);
            strcmp(acStack_19030," ");
            strcat(acStack_19030,acStack_32030);
          }
          jhl_parm_set("time_group",acStack_19030);
          jhl_parm_commit();
        }
      }
      time_group_data(param_1);
      return;
    }
    uVar5 = 0x10;
    acStack_32030[4] = ':';
    acStack_32030[5] = '\'';
    acStack_32030[6] = 'n';
    acStack_32030[7] = 'o';
    acStack_32028[0] = 't';
    acStack_32028[1] = ' ';
    acStack_32028[2] = 'n';
    acStack_32028[3] = 'a';
    uStack_32024._0_1_ = 'm';
    uStack_32024._1_1_ = 'e';
    uStack_32024._2_1_ = '\'';
    uStack_32024._3_1_ = '}';
    uStack_32020 = uStack_32020 & 0xffffff00;
  }
LAB_0047157c:
  builtin_strncpy(acStack_32030,"{err",4);
  httpd_cgi_ret(param_1,acStack_32030,uVar5,4);
  return;
}

