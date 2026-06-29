/* 
 * Function: thd_member_asp2 
 * Address: 0x452120 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x45160c(thd_member_data) 
 */

void thd_member_asp2(undefined4 param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  uint uVar9;
  char *pcVar10;
  code *pcVar11;
  char local_a8 [4];
  char local_a4 [4];
  char local_a0 [4];
  char local_9c [4];
  undefined4 local_98;
  undefined4 local_94;
  char local_90;
  
  iVar3 = httpd_get_parm(param_1,"name");
  iVar4 = httpd_get_parm(param_1,&DAT_0058353c);
  iVar5 = httpd_get_parm(param_1,&DAT_00589404);
  iVar6 = httpd_get_parm(param_1,"id");
  pcVar7 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar7 == (char *)0x0) ||
     ((((iVar8 = strcmp(pcVar7,"add"), iVar8 != 0 && (iVar8 = strcmp(pcVar7,"mod"), iVar8 != 0)) &&
       (iVar8 = strcmp(pcVar7,"def"), iVar8 != 0)) &&
      ((iVar8 = strcmp(pcVar7,"del"), iVar8 != 0 && (iVar8 = strcmp(pcVar7,"delall"), iVar8 != 0))))
     )) {
    pcVar7 = "{\"err\":\"not opt\"}";
    goto LAB_00452440;
  }
  iVar8 = strcmp(pcVar7,"delall");
  if (iVar8 == 0) {
    iVar8 = thd_member_delall();
    if (iVar8 != -1) {
      uVar9 = iVar8 - 1;
      if (iVar8 != 0) goto LAB_00452490;
      jhl_parm_set("thd_group","255|default<");
      goto LAB_00452318;
    }
LAB_00452590:
    pcVar7 = "{\"err\":\"set_opt false!\"}";
LAB_004525a4:
    local_90 = '\0';
    local_a8[0] = '{';
    local_a8[1] = '\"';
    local_a8[2] = 'e';
    local_a8[3] = 'r';
    iVar3 = 0x18;
    local_a4 = *(char (*) [4])(pcVar7 + 4);
    local_a0 = *(char (*) [4])(pcVar7 + 8);
    local_9c = *(char (*) [4])(pcVar7 + 0xc);
    local_98 = *(undefined4 *)(pcVar7 + 0x10);
    local_94 = *(undefined4 *)(pcVar7 + 0x14);
  }
  else {
    iVar8 = strcmp(pcVar7,"def");
    if (iVar8 == 0) {
      iVar8 = thd_member_delall();
      if (iVar8 == -1) goto LAB_00452590;
      pcVar11 = init_def_thd_param;
      if (iVar8 == 0) goto LAB_00452378;
      uVar9 = iVar8 - 1;
LAB_00452490:
      if ((0x37 < uVar9) || (pcVar7 = *(char **)(jhlret_err_str + iVar8 * 4), pcVar7 == (char *)0x0)
         ) {
        pcVar7 = "not find err!";
      }
      iVar3 = sprintf(local_a8,"{\"err\":\"%s\"}",pcVar7);
      goto LAB_004524d0;
    }
    iVar8 = strcmp(pcVar7,"del");
    if ((iVar8 == 0) || (iVar8 = strcmp(pcVar7,"mod"), iVar8 == 0)) {
      if (iVar3 != 0) {
        iVar8 = thd_member_del(iVar3);
        if (iVar8 == -1) goto LAB_00452590;
        if (iVar8 != 0) {
          uVar9 = iVar8 - 1;
          goto LAB_00452490;
        }
        goto LAB_00452278;
      }
    }
    else {
LAB_00452278:
      iVar8 = strcmp(pcVar7,"add");
      if ((iVar8 != 0) && (iVar8 = strcmp(pcVar7,"mod"), iVar8 != 0)) {
LAB_00452318:
        pcVar7 = (char *)mem_malloc(0x100000);
        if (pcVar7 != (char *)0x0) {
          iVar3 = thd_member_get(pcVar7,0x100000);
          pcVar10 = pcVar7;
          if (iVar3 == 0) {
            pcVar10 = "";
          }
          jhl_parm_set("thd_member2",pcVar10);
          mem_free(pcVar7);
          pcVar11 = jhl_parm_commit;
LAB_00452378:
          (*pcVar11)();
          thd_member_data(param_1);
          return;
        }
        pcVar7 = "{\"err\":\"mem_malloc err\"}";
        goto LAB_004525a4;
      }
      uVar2 = 0;
      if (iVar6 != 0) {
        uVar2 = J_atoi(iVar6);
      }
      if (iVar3 != 0) {
        if (iVar4 == 0) {
          pcVar7 = "{\"err\":\"not thd\"}";
        }
        else {
          if (iVar5 != 0) {
            uVar1 = J_atoi(iVar5);
            iVar8 = thd_member_add2(uVar2,uVar1,iVar3,iVar4);
            if (iVar8 == -1) goto LAB_00452590;
            uVar9 = iVar8 - 1;
            if (iVar8 != 0) goto LAB_00452490;
            goto LAB_00452318;
          }
          pcVar7 = "{\"err\":\"not gid\"}";
        }
LAB_00452440:
        local_a8[0] = '{';
        local_a8[1] = '\"';
        local_a8[2] = 'e';
        local_a8[3] = 'r';
        iVar3 = 0x11;
        local_a4 = *(char (*) [4])(pcVar7 + 4);
        local_a0 = *(char (*) [4])(pcVar7 + 8);
        local_9c = *(char (*) [4])(pcVar7 + 0xc);
        local_98 = CONCAT22(local_98._2_2_,0x7d);
        goto LAB_004524d0;
      }
    }
    iVar3 = 0x12;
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
  }
LAB_004524d0:
  httpd_cgi_ret(param_1,local_a8,iVar3,4);
  return;
}

