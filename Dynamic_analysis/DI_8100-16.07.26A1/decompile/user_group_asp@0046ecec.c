/* 
 * Function: user_group_asp 
 * Address: 0x46ecec 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x46eb70(group_template_data) 
 */

void user_group_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *__s1;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  char acStack_32048 [8];
  char acStack_32040 [4];
  char acStack_3203c [4];
  char cStack_32038;
  char acStack_19048 [102400];
  int local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  int local_30;
  
  iVar1 = httpd_get_parm(param_1,"name");
  local_30 = 0;
  pcVar2 = (char *)httpd_get_parm(param_1,"mem");
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_0058797c);
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_00589370);
  pcVar5 = (char *)httpd_get_parm(param_1,"id");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     (((iVar6 = strcmp(__s1,"add"), iVar6 != 0 && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) &&
      (iVar6 = strcmp(__s1,"del"), iVar6 != 0)))) {
    pcVar2 = "{err:\'not opt\'}";
    acStack_3203c[0] = 't';
    acStack_3203c[1] = '\'';
    acStack_3203c[2] = '}';
    acStack_3203c[3] = '\0';
  }
  else {
    if (iVar1 == 0) {
      uVar8 = 0x10;
      cStack_32038 = '\0';
      acStack_32048[4] = ':';
      acStack_32048[5] = '\'';
      acStack_32048[6] = 'n';
      acStack_32048[7] = 'o';
      acStack_32040[0] = 't';
      acStack_32040[1] = ' ';
      acStack_32040[2] = 'n';
      acStack_32040[3] = 'a';
      acStack_3203c[0] = 'm';
      acStack_3203c[1] = 'e';
      acStack_3203c[2] = '\'';
      acStack_3203c[3] = '}';
      goto LAB_0046f0cc;
    }
    iVar6 = strcmp(__s1,"del");
    if (iVar6 == 0) {
      local_48 = iVar1;
      iVar6 = set_group_to_kernel("user_group",__s1,&local_48);
      if (-1 < iVar6) {
        jhl_parm_get("user_group",acStack_32048,0x19000);
        iVar1 = nvparm_del_str(acStack_32048,0x3c,7,iVar1,0x7c,0,acStack_19048);
        if (iVar1 != 0) {
          jhl_parm_set("user_group",acStack_19048);
          jhl_parm_commit();
          restart_xwgl();
          restart_url();
          group_template_data(param_1,"user_group");
          return;
        }
      }
LAB_0046f018:
      group_template_data(param_1,"user_group");
      return;
    }
    iVar6 = strcmp(__s1,"add");
    if ((iVar6 != 0) && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) goto LAB_0046f018;
    if ((pcVar2 != (char *)0x0) && (*pcVar2 != '\0')) {
      if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
        pcVar3 = "1";
      }
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = "all";
      }
      if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
        pcVar5 = "0";
      }
      local_48 = iVar1;
      local_44 = pcVar5;
      local_40 = pcVar4;
      local_3c = pcVar2;
      local_38 = pcVar3;
      iVar6 = set_group_to_kernel("user_group",__s1,&local_48);
      if (-1 < iVar6) {
        iVar7 = strcmp(__s1,"mod");
        if (iVar7 == 0) {
          jhl_parm_get("user_group",acStack_32048,0x19000);
          iVar1 = nvparm_del_str(acStack_32048,0x3c,7,iVar1,0x7c,0,acStack_19048);
          if (iVar1 != 0) {
            local_30 = 1;
          }
        }
        sprintf(acStack_32048,"%s|%d|%s|%s|%s<",local_48,iVar6,local_40,local_3c,local_38);
        if (local_30 == 0) {
          jhl_parm_get("user_group",acStack_19048);
          strcmp(acStack_19048," ");
          strcat(acStack_19048,acStack_32048);
        }
        else {
          strcat(acStack_19048,acStack_32048);
        }
        jhl_parm_set("user_group",acStack_19048);
        jhl_parm_commit();
        restart_xwgl();
        restart_url();
      }
      goto LAB_0046f018;
    }
    pcVar2 = "{err:\'not mem\'}";
    acStack_3203c[0] = 'm';
    acStack_3203c[1] = '\'';
    acStack_3203c[2] = '}';
    acStack_3203c[3] = '\0';
    local_48 = iVar1;
  }
  uVar8 = 0xf;
  acStack_32048._4_4_ = *(undefined4 *)(pcVar2 + 4);
  acStack_32040 = *(char (*) [4])(pcVar2 + 8);
LAB_0046f0cc:
  builtin_strncpy(acStack_32048,"{err",4);
  httpd_cgi_ret(param_1,acStack_32048,uVar8,4);
  return;
}

