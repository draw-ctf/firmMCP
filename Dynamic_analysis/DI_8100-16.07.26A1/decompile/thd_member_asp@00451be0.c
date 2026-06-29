/* 
 * Function: thd_member_asp 
 * Address: 0x451be0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x45160c(thd_member_data) 
 */

void thd_member_asp(undefined4 param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char *pcVar9;
  int iVar10;
  uint uVar11;
  char *pcVar12;
  char local_a8 [4];
  undefined4 local_a4;
  undefined4 local_a0;
  char local_9c [4];
  uint local_98;
  undefined2 local_94;
  char local_92;
  
  iVar4 = httpd_get_parm(param_1,"name");
  iVar5 = httpd_get_parm(param_1,&DAT_0058353c);
  iVar6 = httpd_get_parm(param_1,"type");
  iVar7 = httpd_get_parm(param_1,&DAT_00589404);
  iVar8 = httpd_get_parm(param_1,"id");
  pcVar9 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar9 == (char *)0x0) ||
     ((((iVar10 = strcmp(pcVar9,"add"), iVar10 != 0 && (iVar10 = strcmp(pcVar9,"mod"), iVar10 != 0))
       && (iVar10 = strcmp(pcVar9,"del"), iVar10 != 0)) &&
      (iVar10 = strcmp(pcVar9,"delall"), iVar10 != 0)))) {
    pcVar9 = "{err:\'not opt\'}";
    local_9c[0] = 't';
    local_9c[1] = '\'';
    local_9c[2] = '}';
    local_9c[3] = '\0';
    goto LAB_00451f18;
  }
  iVar10 = strcmp(pcVar9,"delall");
  if (iVar10 == 0) {
    iVar10 = thd_member_delall();
    if (iVar10 == -1) {
LAB_00452030:
      pcVar9 = "{err:\'set_opt false!\'}";
    }
    else {
      uVar11 = iVar10 - 1;
      if (iVar10 != 0) {
LAB_00451f58:
        if ((0x37 < uVar11) ||
           (pcVar9 = *(char **)(jhlret_err_str + iVar10 * 4), pcVar9 == (char *)0x0)) {
          pcVar9 = "not find err!";
        }
        iVar4 = sprintf(local_a8,"{err:\'%s\'}",pcVar9);
        goto LAB_00451f98;
      }
      jhl_parm_set("thd_group","255|default<");
LAB_00451e08:
      pcVar9 = (char *)mem_malloc(0x100000);
      if (pcVar9 != (char *)0x0) {
        iVar4 = thd_member_get(pcVar9,0x100000);
        pcVar12 = pcVar9;
        if (iVar4 == 0) {
          pcVar12 = "";
        }
        jhl_parm_set("thd_member2",pcVar12);
        mem_free(pcVar9);
        jhl_parm_commit();
        thd_member_data(param_1);
        return;
      }
      pcVar9 = "{err:\'mem_malloc err\'}";
    }
    local_92 = '\0';
    local_a8[0] = '{';
    local_a8[1] = 'e';
    local_a8[2] = 'r';
    local_a8[3] = 'r';
    iVar4 = 0x16;
    local_a4 = *(undefined4 *)(pcVar9 + 4);
    local_a0 = *(undefined4 *)(pcVar9 + 8);
    local_9c = *(char (*) [4])(pcVar9 + 0xc);
    local_98 = *(uint *)(pcVar9 + 0x10);
    local_94 = *(undefined2 *)(pcVar9 + 0x14);
    goto LAB_00451f98;
  }
  iVar10 = strcmp(pcVar9,"del");
  if ((iVar10 == 0) || (iVar10 = strcmp(pcVar9,"mod"), iVar10 == 0)) {
    if (iVar4 != 0) {
      iVar10 = thd_member_del(iVar4);
      if (iVar10 == -1) goto LAB_00452030;
      uVar11 = iVar10 - 1;
      if (iVar10 != 0) goto LAB_00451f58;
      goto LAB_00451d60;
    }
LAB_0045207c:
    pcVar9 = "{err:\'not name\'}";
LAB_0045208c:
    local_a8[0] = '{';
    local_a8[1] = 'e';
    local_a8[2] = 'r';
    local_a8[3] = 'r';
    iVar4 = 0x10;
    local_a4 = *(undefined4 *)(pcVar9 + 4);
    local_a0 = *(undefined4 *)(pcVar9 + 8);
    local_9c = *(char (*) [4])(pcVar9 + 0xc);
    local_98 = local_98 & 0xffffff00;
  }
  else {
LAB_00451d60:
    iVar10 = strcmp(pcVar9,"add");
    if ((iVar10 != 0) && (iVar10 = strcmp(pcVar9,"mod"), iVar10 != 0)) goto LAB_00451e08;
    uVar3 = 0;
    if (iVar8 != 0) {
      uVar3 = J_atoi(iVar8);
    }
    if (iVar4 == 0) goto LAB_0045207c;
    if (iVar5 == 0) {
      pcVar9 = "{err:\'not thd\'}";
      local_9c[0] = 'd';
      local_9c[1] = '\'';
      local_9c[2] = '}';
      local_9c[3] = '\0';
    }
    else {
      if (iVar7 != 0) {
        if (iVar6 != 0) {
          uVar1 = J_atoi(iVar6);
          uVar2 = J_atoi(iVar7);
          iVar10 = thd_member_add(uVar3,uVar2,iVar4,iVar5,uVar1);
          if (iVar10 == -1) goto LAB_00452030;
          uVar11 = iVar10 - 1;
          if (iVar10 != 0) goto LAB_00451f58;
          goto LAB_00451e08;
        }
        pcVar9 = "{err:\'not type\'}";
        goto LAB_0045208c;
      }
      pcVar9 = "{err:\'not gid\'}";
      local_9c[0] = 'd';
      local_9c[1] = '\'';
      local_9c[2] = '}';
      local_9c[3] = '\0';
    }
LAB_00451f18:
    local_a8[0] = '{';
    local_a8[1] = 'e';
    local_a8[2] = 'r';
    local_a8[3] = 'r';
    iVar4 = 0xf;
    local_a4 = *(undefined4 *)(pcVar9 + 4);
    local_a0 = *(undefined4 *)(pcVar9 + 8);
  }
LAB_00451f98:
  httpd_cgi_ret(param_1,local_a8,iVar4,4);
  return;
}

