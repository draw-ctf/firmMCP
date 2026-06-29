/* 
 * Function: FUN_004471bc 
 * Address: 0x4471bc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x446e24(group_data), 0x446f50(group_del), 0x446fe4(group_add), 0x44708c(group_get) 
 */

void FUN_004471bc(undefined4 param_1)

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
  uint local_2810;
  char local_280c [2];
  char local_280a;
  
  iVar2 = httpd_get_parm(param_1,"name");
  iVar3 = httpd_get_parm(param_1,"id");
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar4 == (char *)0x0) {
LAB_0044727c:
    iVar2 = 0xf;
    local_2820[0] = '{';
    local_2820[1] = 'e';
    local_2820[2] = 'r';
    local_2820[3] = 'r';
    local_2814[0] = 't';
    local_2814[1] = '\'';
    local_2814[2] = '}';
    local_2814[3] = '\0';
    local_281c[0] = ':';
    local_281c[1] = '\'';
    local_281c[2] = 'n';
    local_281c[3] = 'o';
    local_2818[0] = 't';
    local_2818[1] = ' ';
    local_2818[2] = 'o';
    local_2818[3] = 'p';
    goto LAB_004472a8;
  }
  iVar5 = strcmp(pcVar4,"add");
  if (iVar5 != 0) {
    iVar5 = strcmp(pcVar4,"del");
    if (iVar5 != 0) goto LAB_0044727c;
  }
  iVar5 = strcmp(pcVar4,"del");
  if (iVar5 == 0) {
    if (iVar3 == 0) {
      iVar2 = 0x10;
      local_2820[0] = '{';
      local_2820[1] = 'e';
      local_2820[2] = 'r';
      local_2820[3] = 'r';
      local_281c[0] = ':';
      local_281c[1] = '\'';
      local_281c[2] = 'i';
      local_281c[3] = 'd';
      local_2818[0] = ' ';
      local_2818[1] = -0x4c;
      local_2818[2] = -0x13;
      local_2818[3] = -0x32;
      local_2814[0] = -0xd;
      local_2814[1] = '!';
      local_2814[2] = '\'';
      local_2814[3] = '}';
      local_2810 = local_2810 & 0xffffff00;
      goto LAB_004472a8;
    }
    uVar1 = J_atoi(iVar3);
    iVar3 = group_del(uVar1);
    if (iVar3 == -1) {
LAB_00447454:
      iVar2 = 0x16;
      local_2820[0] = '{';
      local_2820[1] = 'e';
      local_2820[2] = 'r';
      local_2820[3] = 'r';
      local_280a = '\0';
      local_281c[0] = ':';
      local_281c[1] = '\'';
      local_281c[2] = 's';
      local_281c[3] = 'e';
      local_2818[0] = 't';
      local_2818[1] = '_';
      local_2818[2] = 'o';
      local_2818[3] = 'p';
      local_2814[0] = 't';
      local_2814[1] = ' ';
      local_2814[2] = 'f';
      local_2814[3] = 'a';
      local_2810._0_1_ = 'l';
      local_2810._1_1_ = 's';
      local_2810._2_1_ = 'e';
      local_2810._3_1_ = '!';
      local_280c[0] = '\'';
      local_280c[1] = '}';
      goto LAB_004472a8;
    }
    if (iVar3 == 0) goto LAB_00447338;
  }
  else {
LAB_00447338:
    iVar3 = strcmp(pcVar4,"add");
    if (iVar3 != 0) {
LAB_00447378:
      iVar2 = group_get(local_2820,0x2800);
      if (iVar2 == 0) {
        pcVar4 = "";
      }
      else {
        pcVar4 = local_2820;
      }
      jhl_parm_set("group",pcVar4);
      jhl_parm_commit();
      group_data(param_1);
      return;
    }
    if (iVar2 == 0) {
      iVar2 = 0x12;
      local_2820[0] = '{';
      local_2820[1] = 'e';
      local_2820[2] = 'r';
      local_2820[3] = 'r';
      local_281c[0] = ':';
      local_281c[1] = '\'';
      local_281c[2] = 'n';
      local_281c[3] = 'a';
      local_2818[0] = 'm';
      local_2818[1] = 'e';
      local_2818[2] = ' ';
      local_2818[3] = -0x4c;
      local_2814[0] = -0x13;
      local_2814[1] = -0x32;
      local_2814[2] = -0xd;
      local_2814[3] = '!';
      local_2810 = CONCAT13(local_2810._3_1_,0x7d27);
      goto LAB_004472a8;
    }
    iVar3 = group_add(iVar2);
    if (iVar3 == -1) goto LAB_00447454;
    if (iVar3 == 0) goto LAB_00447378;
  }
  if (iVar3 - 1U < 0x38) {
    pcVar4 = *(char **)(jhlret_err_str + iVar3 * 4);
    if (pcVar4 == (char *)0x0) goto LAB_0044744c;
  }
  else {
LAB_0044744c:
    pcVar4 = "not find err!";
  }
  iVar2 = sprintf(local_2820,"{err:\'%s\'}",pcVar4);
LAB_004472a8:
  httpd_cgi_ret(param_1,local_2820,iVar2,4);
  return;
}

