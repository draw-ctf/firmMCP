/* 
 * Function: url_group_asp 
 * Address: 0x4801d0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x480070(url_group_data) 
 */

void url_group_asp(undefined4 param_1)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  char local_2820 [4];
  char local_281c [4];
  char local_2818 [4];
  char local_2814 [4];
  undefined3 local_2810;
  char cStack_280d;
  uint local_280c;
  char local_2808;
  
  iVar2 = httpd_get_parm(param_1,"name");
  iVar3 = httpd_get_parm(param_1,"id");
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar4 == (char *)0x0) {
LAB_00480290:
    iVar2 = 0x11;
    local_2820[0] = '{';
    local_2820[1] = '\"';
    local_2820[2] = 'e';
    local_2820[3] = 'r';
    local_281c[0] = 'r';
    local_281c[1] = '\"';
    local_281c[2] = ':';
    local_281c[3] = '\"';
    local_2818[0] = 'n';
    local_2818[1] = 'o';
    local_2818[2] = 't';
    local_2818[3] = ' ';
    local_2814[0] = 'o';
    local_2814[1] = 'p';
    local_2814[2] = 't';
    local_2814[3] = '\"';
    local_2810._0_1_ = '}';
    local_2810._1_1_ = '\0';
    goto LAB_004802c4;
  }
  iVar5 = strcmp(pcVar4,"add");
  if (iVar5 != 0) {
    iVar5 = strcmp(pcVar4,"del");
    if (iVar5 != 0) goto LAB_00480290;
  }
  iVar5 = strcmp(pcVar4,"del");
  if (iVar5 == 0) {
    if (iVar3 == 0) {
      iVar2 = 0x12;
      local_2820[0] = '{';
      local_2820[1] = '\"';
      local_2820[2] = 'e';
      local_2820[3] = 'r';
      local_281c[0] = 'r';
      local_281c[1] = '\"';
      local_281c[2] = ':';
      local_281c[3] = '\"';
      local_2818[0] = 'i';
      local_2818[1] = 'd';
      local_2818[2] = ' ';
      local_2818[3] = -0x4c;
      local_2814[0] = -0x13;
      local_2814[1] = -0x32;
      local_2814[2] = -0xd;
      local_2814[3] = '!';
      local_2810 = 0x7d22;
      goto LAB_004802c4;
    }
    uVar1 = J_atoi(iVar3);
    iVar3 = url_group_del(uVar1);
    if (iVar3 == -1) {
LAB_00480478:
      iVar2 = 0x18;
      local_2820[0] = '{';
      local_2820[1] = '\"';
      local_2820[2] = 'e';
      local_2820[3] = 'r';
      local_2808 = '\0';
      local_281c[0] = 'r';
      local_281c[1] = '\"';
      local_281c[2] = ':';
      local_281c[3] = '\"';
      local_2818[0] = 's';
      local_2818[1] = 'e';
      local_2818[2] = 't';
      local_2818[3] = '_';
      local_2814[0] = 'o';
      local_2814[1] = 'p';
      local_2814[2] = 't';
      local_2814[3] = ' ';
      local_2810._0_1_ = 'f';
      local_2810._1_1_ = 'a';
      local_2810._2_1_ = 'l';
      cStack_280d = 's';
      local_280c._0_1_ = 'e';
      local_280c._1_1_ = '!';
      local_280c._2_1_ = '\"';
      local_280c._3_1_ = '}';
      goto LAB_004802c4;
    }
    if (iVar3 == 0) goto LAB_00480354;
  }
  else {
LAB_00480354:
    iVar3 = strcmp(pcVar4,"add");
    if (iVar3 != 0) {
LAB_0048039c:
      iVar2 = url_group_get(local_2820,0x2800);
      if (iVar2 == 0) {
        pcVar4 = "";
      }
      else {
        pcVar4 = local_2820;
      }
      jhl_parm_set("url_group",pcVar4);
      jhl_parm_commit();
      url_group_data(param_1);
      return;
    }
    if (iVar2 == 0) {
      iVar2 = 0x14;
      local_2820[0] = '{';
      local_2820[1] = '\"';
      local_2820[2] = 'e';
      local_2820[3] = 'r';
      local_281c[0] = 'r';
      local_281c[1] = '\"';
      local_281c[2] = ':';
      local_281c[3] = '\"';
      local_2818[0] = 'n';
      local_2818[1] = 'a';
      local_2818[2] = 'm';
      local_2818[3] = 'e';
      local_2814[0] = ' ';
      local_2814[1] = -0x4c;
      local_2814[2] = -0x13;
      local_2814[3] = -0x32;
      local_2810._0_1_ = -0xd;
      local_2810._1_1_ = '!';
      local_2810._2_1_ = '\"';
      cStack_280d = '}';
      local_280c = local_280c & 0xffffff00;
      goto LAB_004802c4;
    }
    iVar3 = url_group_add(iVar2,0,0);
    if (iVar3 == -1) goto LAB_00480478;
    if (iVar3 == 0) goto LAB_0048039c;
  }
  if (iVar3 - 1U < 0x38) {
    pcVar4 = *(char **)(jhlret_err_str + iVar3 * 4);
    if (pcVar4 == (char *)0x0) goto LAB_00480470;
  }
  else {
LAB_00480470:
    pcVar4 = "not find err!";
  }
  iVar2 = sprintf(local_2820,"{\"err\":\"%s\"}",pcVar4);
LAB_004802c4:
  httpd_cgi_ret(param_1,local_2820,iVar2,4);
  return;
}

