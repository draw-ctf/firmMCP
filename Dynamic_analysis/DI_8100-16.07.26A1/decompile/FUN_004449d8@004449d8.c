/* 
 * Function: FUN_004449d8 
 * Address: 0x4449d8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x444370(__webuser_alloc), 0x4443cc(__webuser_free), 0x4443f0(__webuser_find), 0x4446a0(webuser_get), 0x444888(webuser_data) 
 */

void FUN_004449d8(undefined4 param_1)

{
  char *pcVar1;
  char *__src;
  int iVar2;
  int iVar3;
  char *__src_00;
  char *__s1;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int *piVar7;
  int *piVar8;
  undefined4 local_2840;
  char local_283c [4];
  char local_2838 [4];
  char local_2834 [4];
  uint local_2830;
  undefined2 local_282c;
  undefined *local_40;
  char *local_3c;
  char *local_38;
  undefined4 local_34;
  char *local_30;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"en");
  __src = (char *)httpd_get_parm(param_1,&DAT_005849b8);
  local_30 = (char *)httpd_get_parm(param_1,&DAT_00585b94);
  iVar2 = httpd_get_parm(param_1,&DAT_00582880);
  iVar3 = httpd_get_parm(param_1,"mac");
  __src_00 = (char *)httpd_get_parm(param_1,"msg");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (__s1 == (char *)0x0) {
LAB_00444cd4:
    uVar6 = 0xf;
    local_2834[0] = 't';
    local_2834[1] = '\'';
    local_2834[2] = '}';
    local_2834[3] = '\0';
    local_283c[0] = ':';
    local_283c[1] = '\'';
    local_283c[2] = 'n';
    local_283c[3] = 'o';
    local_2838[0] = 't';
    local_2838[1] = ' ';
    local_2838[2] = 'o';
    local_2838[3] = 'p';
    goto LAB_00444d00;
  }
  iVar4 = strcmp(__s1,"add");
  if (iVar4 != 0) {
    iVar4 = strcmp(__s1,"del");
    if (iVar4 != 0) {
      iVar4 = strcmp(__s1,"mod");
      if (iVar4 != 0) {
        iVar4 = strcmp(__s1,"def");
        if (iVar4 != 0) goto LAB_00444cd4;
      }
    }
  }
  iVar4 = strcmp(__s1,"def");
  if (iVar4 == 0) {
    pcVar1 = (char *)httpd_get_parm(param_1,&DAT_00580634);
    iVar2 = strcmp(pcVar1,"on");
    if (iVar2 != 0) {
      iVar2 = strcmp(pcVar1,"off");
      if (iVar2 != 0) {
        uVar6 = 0x13;
        local_2830._0_1_ = 'r';
        local_2830._1_1_ = '\'';
        local_2830._2_1_ = '}';
        local_2830._3_1_ = '\0';
        local_283c[0] = ':';
        local_283c[1] = '\'';
        local_283c[2] = 'd';
        local_283c[3] = 'e';
        local_2838[0] = 'f';
        local_2838[1] = ' ';
        local_2838[2] = 'v';
        local_2838[3] = 'a';
        local_2834[0] = 'l';
        local_2834[1] = ' ';
        local_2834[2] = 'e';
        local_2834[3] = 'r';
        goto LAB_00444d00;
      }
    }
    local_40 = &DAT_005849bc;
    local_3c = "webuser";
    local_34 = 0;
    local_38 = pcVar1;
    _eval(&local_40,0,0,0);
    jhl_parm_set("webuserDEF",pcVar1);
    goto LAB_00444c48;
  }
  if (__src == (char *)0x0) {
    uVar6 = 0x10;
    local_283c[0] = ':';
    local_283c[1] = '\'';
    local_283c[2] = 'n';
    local_283c[3] = 'o';
    local_2838[0] = 't';
    local_2838[1] = ' ';
    local_2838[2] = 'u';
    local_2838[3] = 's';
    local_2834[0] = 'e';
    local_2834[1] = 'r';
    local_2834[2] = '\'';
    local_2834[3] = '}';
    local_2830 = local_2830 & 0xffffff00;
    goto LAB_00444d00;
  }
  iVar4 = strcmp(__s1,"del");
  if (iVar4 == 0) {
    piVar7 = (int *)__webuser_find(__src);
    if (piVar7 != (int *)0x0) {
      piVar8 = (int *)piVar7[1];
      iVar4 = *piVar7;
      *piVar8 = iVar4;
      *piVar7 = 0x100100;
      *(int **)(iVar4 + 4) = piVar8;
      piVar7[1] = (int)&DAT_00200200;
      __webuser_free(piVar7);
    }
  }
  iVar4 = strcmp(__s1,"add");
  if (iVar4 == 0) {
LAB_00444b68:
    puVar5 = (undefined4 *)__webuser_find(__src);
    if (puVar5 == (undefined4 *)0x0) {
      puVar5 = (undefined4 *)__webuser_alloc();
      if (puVar5 == (undefined4 *)0x0) {
        uVar6 = 0x14;
        local_283c[0] = ':';
        local_283c[1] = '\'';
        local_283c[2] = -0x31;
        local_283c[3] = -0x4b;
        local_2838[0] = -0x33;
        local_2838[1] = -0x4d;
        local_2838[2] = -0x3c;
        local_2838[3] = -0x26;
        local_2834[0] = -0x4c;
        local_2834[1] = -0x1a;
        local_2834[2] = -0x4e;
        local_2834[3] = -0x45;
        local_2830 = 0x7d27bbb9;
        local_282c = (ushort)local_282c._1_1_ << 8;
        goto LAB_00444d00;
      }
      strncpy((char *)(puVar5 + 2),__src,4);
      *puVar5 = webuser_list;
      *(undefined4 **)(webuser_list + 4) = puVar5;
      webuser_list = (undefined *)puVar5;
      puVar5[1] = &webuser_list;
    }
    if (iVar2 == 0) {
      puVar5[0x12] = 0;
    }
    else {
      uVar6 = get_ip_from_str(iVar2);
      puVar5[0x12] = uVar6;
    }
    iVar2 = strcmp(pcVar1,"ON");
    if (iVar2 == 0) {
      *(undefined1 *)((int)puVar5 + 0x52) = 1;
      if (iVar3 != 0) goto LAB_00444bc0;
LAB_00444e2c:
      *(undefined1 *)((int)puVar5 + 0x53) = 0;
    }
    else {
      *(undefined1 *)((int)puVar5 + 0x52) = 0;
      if (iVar3 == 0) goto LAB_00444e2c;
LAB_00444bc0:
      iVar2 = StrToMac(iVar3,puVar5 + 0x13);
      if (iVar2 != 0) {
        uVar6 = 0x15;
        local_282c = 0x7d;
        local_283c[0] = ':';
        local_283c[1] = '\'';
        local_283c[2] = 'M';
        local_283c[3] = 'A';
        local_2838[0] = 'C';
        local_2838[1] = ' ';
        local_2838[2] = -0x4b;
        local_2838[3] = -0x28;
        local_2834[0] = -0x2a;
        local_2834[1] = -0x49;
        local_2834[2] = -0x4c;
        local_2834[3] = -0x13;
        local_2830 = 0x2721f3ce;
LAB_00444d00:
        local_2840 = 0x7272657b;
        httpd_cgi_ret(param_1,&local_2840,uVar6,4);
        return;
      }
      *(undefined1 *)((int)puVar5 + 0x53) = 1;
    }
    strncpy((char *)(puVar5 + 10),local_30,0x1f);
    strncpy((char *)(puVar5 + 0x15),__src_00,0x3f);
  }
  else {
    iVar4 = strcmp(__s1,"mod");
    if (iVar4 == 0) goto LAB_00444b68;
  }
  iVar2 = webuser_get(&local_2840,0x2800);
  if (iVar2 == 0) {
    jhl_parm_set("webusers","");
  }
  else {
    jhl_parm_set("webusers",&local_2840);
  }
LAB_00444c48:
  webuser_data(param_1);
  return;
}

