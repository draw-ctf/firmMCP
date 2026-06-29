/* 
 * Function: url_member_asp 
 * Address: 0x480a04 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x4807f0(url_member_data) 
 */

void url_member_asp(undefined4 param_1)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  uint uVar8;
  char *pcVar9;
  char local_a8 [4];
  char local_a4 [4];
  char local_a0 [4];
  char local_9c [4];
  undefined4 local_98;
  undefined4 local_94;
  char local_90;
  
  iVar2 = httpd_get_parm(param_1,"name");
  iVar3 = httpd_get_parm(param_1,&DAT_0058b36c);
  iVar4 = httpd_get_parm(param_1,&DAT_0058b368);
  iVar5 = httpd_get_parm(param_1,&DAT_00589404);
  pcVar6 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar6 == (char *)0x0) ||
     ((((iVar7 = strcmp(pcVar6,"add"), iVar7 != 0 && (iVar7 = strcmp(pcVar6,"mod"), iVar7 != 0)) &&
       (iVar7 = strcmp(pcVar6,"del"), iVar7 != 0)) && (iVar7 = strcmp(pcVar6,"delall"), iVar7 != 0))
     )) {
    pcVar6 = "{\"err\":\"not opt\"}";
    goto LAB_00480cdc;
  }
  iVar7 = strcmp(pcVar6,"delall");
  if (iVar7 == 0) {
    iVar4 = url_member_delall();
    if (iVar4 != -1) {
      if (iVar4 != 0) {
        uVar8 = iVar4 - 1;
LAB_00480d28:
        if ((0x37 < uVar8) ||
           (pcVar6 = *(char **)(jhlret_err_str + iVar4 * 4), pcVar6 == (char *)0x0)) {
          pcVar6 = "not find err!";
        }
        iVar2 = sprintf(local_a8,"{\"err\":\"%s\"}",pcVar6);
        goto LAB_00480d68;
      }
      pcVar6 = (char *)mem_malloc(0x100000);
      if (pcVar6 != (char *)0x0) {
        iVar2 = url_group_get(pcVar6,0x100000);
        pcVar9 = pcVar6;
        if (iVar2 == 0) {
          pcVar9 = "";
        }
        jhl_parm_set("url_group",pcVar9);
        mem_free(pcVar6);
        goto LAB_00480bd0;
      }
      goto LAB_00480e9c;
    }
LAB_00480e3c:
    pcVar6 = "{\"err\":\"set_opt false!\"}";
  }
  else {
    iVar7 = strcmp(pcVar6,"del");
    if ((iVar7 == 0) || (iVar7 = strcmp(pcVar6,"mod"), iVar7 == 0)) {
      if (iVar4 == 0) {
        pcVar6 = "{\"err\":\"not url\"}";
        goto LAB_00480cdc;
      }
      iVar4 = url_member_del(iVar4);
      if (iVar4 == -1) goto LAB_00480e3c;
      uVar8 = iVar4 - 1;
      if (iVar4 != 0) goto LAB_00480d28;
    }
    iVar4 = strcmp(pcVar6,"add");
    if ((iVar4 == 0) || (iVar4 = strcmp(pcVar6,"mod"), iVar4 == 0)) {
      if (iVar2 == 0) {
        iVar2 = 0x12;
        local_a8[0] = '{';
        local_a8[1] = '\"';
        local_a8[2] = 'e';
        local_a8[3] = 'r';
        local_a4[0] = 'r';
        local_a4[1] = '\"';
        local_a4[2] = ':';
        local_a4[3] = '\"';
        local_a0[0] = 'n';
        local_a0[1] = 'o';
        local_a0[2] = 't';
        local_a0[3] = ' ';
        local_9c[0] = 'n';
        local_9c[1] = 'a';
        local_9c[2] = 'm';
        local_9c[3] = 'e';
        local_98 = CONCAT13(local_98._3_1_,0x7d22);
        goto LAB_00480d68;
      }
      if (iVar3 == 0) {
        pcVar6 = "{\"err\":\"not thd\"}";
      }
      else {
        if (iVar5 != 0) {
          uVar1 = J_atoi(iVar5);
          iVar4 = url_member_add(uVar1,iVar2,iVar3,0);
          if (iVar4 == -1) goto LAB_00480e3c;
          uVar8 = iVar4 - 1;
          if (iVar4 != 0) goto LAB_00480d28;
          goto LAB_00480bd0;
        }
        pcVar6 = "{\"err\":\"not gid\"}";
      }
LAB_00480cdc:
      local_a8[0] = '{';
      local_a8[1] = '\"';
      local_a8[2] = 'e';
      local_a8[3] = 'r';
      iVar2 = 0x11;
      local_a4 = *(char (*) [4])(pcVar6 + 4);
      local_a0 = *(char (*) [4])(pcVar6 + 8);
      local_9c = *(char (*) [4])(pcVar6 + 0xc);
      local_98 = CONCAT22(local_98._2_2_,0x7d);
      goto LAB_00480d68;
    }
LAB_00480bd0:
    pcVar6 = (char *)mem_malloc(0x100000);
    if (pcVar6 != (char *)0x0) {
      iVar2 = url_member_get(pcVar6,0x100000);
      pcVar9 = pcVar6;
      if (iVar2 == 0) {
        pcVar9 = "";
      }
      jhl_parm_set("url_member",pcVar9);
      jhl_parm_commit();
      mem_free(pcVar6);
      url_member_data(param_1);
      return;
    }
LAB_00480e9c:
    pcVar6 = "{\"err\":\"malloc mem err\"}";
  }
  local_90 = '\0';
  local_a8[0] = '{';
  local_a8[1] = '\"';
  local_a8[2] = 'e';
  local_a8[3] = 'r';
  iVar2 = 0x18;
  local_a4 = *(char (*) [4])(pcVar6 + 4);
  local_a0 = *(char (*) [4])(pcVar6 + 8);
  local_9c = *(char (*) [4])(pcVar6 + 0xc);
  local_98 = *(undefined4 *)(pcVar6 + 0x10);
  local_94 = *(undefined4 *)(pcVar6 + 0x14);
LAB_00480d68:
  httpd_cgi_ret(param_1,local_a8,iVar2,4);
  return;
}

