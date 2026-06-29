/* 
 * Function: FUN_0042b08c 
 * Address: 0x42b08c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0042b08c(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  size_t __maxlen;
  int iVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  int iVar13;
  char acStack_58f8 [10240];
  undefined1 auStack_30f8 [10240];
  undefined4 local_8f8 [512];
  char *local_f8;
  char *local_f4;
  char *local_f0;
  char *local_ec;
  char *local_e8;
  char *local_e4;
  undefined *local_e0;
  char *local_dc;
  char *local_d8;
  int local_d4;
  undefined2 *local_d0;
  undefined2 *local_cc;
  char *local_c8;
  undefined2 *local_c4;
  char local_b8 [4];
  char local_b4 [4];
  undefined4 local_b0 [2];
  char local_a8 [4];
  uint local_a4;
  char local_a0 [4];
  char local_9c;
  int local_38;
  char local_34 [4];
  int local_30;
  
  memset(acStack_58f8,0,0x2800);
  memset(auStack_30f8,0,0x2800);
  memset(local_b8,0,0x80);
  iVar10 = 0;
  pcVar1 = (char *)httpd_get_parm(param_1,"name");
  iVar2 = httpd_get_parm(param_1,&DAT_0058015c);
  local_38 = 0;
  if ((pcVar1 == (char *)0x0) || (iVar2 == 0)) {
    pcVar1 = "{\"ret\":\"1\",\"msg\":\"name or wans is not\"}";
    pcVar9 = local_b8;
    do {
      pcVar8 = pcVar9;
      pcVar7 = pcVar1;
      uVar11 = *(undefined4 *)(pcVar7 + 4);
      uVar5 = *(undefined4 *)(pcVar7 + 8);
      uVar6 = *(undefined4 *)(pcVar7 + 0xc);
      *(undefined4 *)pcVar8 = *(undefined4 *)pcVar7;
      *(undefined4 *)(pcVar8 + 4) = uVar11;
      *(undefined4 *)(pcVar8 + 8) = uVar5;
      *(undefined4 *)(pcVar8 + 0xc) = uVar6;
      pcVar9 = pcVar8 + 0x10;
      pcVar1 = pcVar7 + 0x10;
    } while (pcVar7 + 0x10 != "s not\"}");
    *(undefined4 *)(pcVar8 + 0x14) = *(undefined4 *)(pcVar7 + 0x14);
    pcVar9[0] = 's';
    pcVar9[1] = ' ';
    pcVar9[2] = 'n';
    pcVar9[3] = 'o';
    httpd_cgi_ret(param_1,local_b8,0,4);
    return;
  }
  jhl_parm_get("mrprot",auStack_30f8,0x2800);
  puVar12 = local_8f8;
  iVar3 = split_string(auStack_30f8,0x3c,puVar12,0x200);
  if (0 < iVar3) {
    local_30 = iVar3 + -1;
    iVar13 = 0;
    if (0 < iVar3 + -1) {
      builtin_strncpy(local_34,"{\"re",4);
      do {
        while( true ) {
          split_string(*puVar12,0x7c,&local_f8,0x10);
          pcVar9 = local_f8;
          iVar3 = -iVar10;
          __maxlen = iVar3 + 0x2800;
          iVar4 = strcmp(pcVar1,local_f8);
          iVar13 = iVar13 + 1;
          puVar12 = puVar12 + 1;
          if (iVar4 == 0) break;
          iVar4 = snprintf(acStack_58f8 + iVar10,__maxlen,
                           "%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",pcVar9,local_f4,local_f0,
                           local_ec,local_e8,local_e4,local_e0,local_dc,local_d8,local_d4,local_d0,
                           local_cc,local_c8,local_c4);
          if ((int)__maxlen <= iVar4) {
            iVar4 = iVar3 + 0x27ff;
          }
          iVar10 = iVar10 + iVar4;
          if (local_30 <= iVar13) goto LAB_0042b394;
        }
        iVar4 = snprintf(acStack_58f8 + iVar10,__maxlen,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<"
                         ,pcVar9,local_f4,local_f0,local_ec,local_e8,local_e4,local_e0,local_dc,
                         local_d8,iVar2,local_d0,local_cc,local_c8,local_c4);
        if ((int)__maxlen <= iVar4) {
          iVar4 = iVar3 + 0x27ff;
        }
        iVar10 = iVar10 + iVar4;
        local_38 = 1;
        iVar3 = set_rule_to_kernel(&DAT_0057fdac,&DAT_00580134,&local_f8);
        if (iVar3 != 0) {
          uVar11 = 0x1c;
          local_9c = '\0';
          local_b4[0] = 't';
          local_b4[1] = '\"';
          local_b4[2] = ':';
          local_b4[3] = '1';
          local_a8[0] = 'm';
          local_a8[1] = 'o';
          local_a8[2] = 'd';
          local_a8[3] = ' ';
          local_a4._0_1_ = 'i';
          local_a4._1_1_ = 's';
          local_a4._2_1_ = ' ';
          local_a4._3_1_ = 'e';
          local_a0[0] = 'r';
          local_a0[1] = 'r';
          local_a0[2] = '\"';
          local_a0[3] = '}';
          local_b8[0] = local_34[0];
          local_b8[1] = local_34[1];
          local_b8[2] = local_34[2];
          local_b8[3] = local_34[3];
          goto LAB_0042b4cc;
        }
      } while (iVar13 < local_30);
LAB_0042b394:
      if (local_38 != 0) goto LAB_0042b46c;
    }
  }
  local_f0 = "";
  local_f4 = "1";
  local_d0 = &DAT_00584bf0;
  local_e0 = &DAT_0057fdc0;
  local_f8 = pcVar1;
  local_ec = local_f0;
  local_e8 = local_f0;
  local_e4 = local_f0;
  local_dc = local_f4;
  local_d8 = local_f4;
  local_d4 = iVar2;
  local_cc = local_d0;
  local_c8 = local_f0;
  local_c4 = local_d0;
  snprintf(acStack_58f8 + iVar10,0x2800 - iVar10,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",pcVar1
           ,"1","","","","",&DAT_0057fdc0,"1","1",iVar2,&DAT_00584bf0,&DAT_00584bf0,"",&DAT_00584bf0
          );
  set_rule_to_kernel(&DAT_0057fdac,&DAT_0057fdc4,&local_f8);
LAB_0042b46c:
  jhl_parm_set("mrprot",acStack_58f8);
  uVar11 = 0x14;
  jhl_parm_commit();
  local_b8[0] = '{';
  local_b8[1] = '\"';
  local_b8[2] = 'r';
  local_b8[3] = 'e';
  local_b4[0] = 't';
  local_b4[1] = '\"';
  local_b4[2] = ':';
  local_b4[3] = '0';
  local_a8[0] = 'o';
  local_a8[1] = 'k';
  local_a8[2] = '\"';
  local_a8[3] = '}';
  local_a4 = local_a4 & 0xffffff00;
LAB_0042b4cc:
  local_b0[1] = 0x223a2267;
  local_b0[0] = 0x736d222c;
  httpd_cgi_ret(param_1,local_b8,uVar11,4);
  return;
}

