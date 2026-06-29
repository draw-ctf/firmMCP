/* 
 * Function: thd_group_asp 
 * Address: 0x451254 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x450df4(thd_group_data) 
 */

void thd_group_asp(undefined4 param_1)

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
  char local_2810 [4];
  char local_280c [4];
  char local_2808;
  
  iVar2 = httpd_get_parm(param_1,"name");
  iVar3 = httpd_get_parm(param_1,"id");
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar4 == (char *)0x0) {
LAB_00451330:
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
    local_2810[0] = '}';
    local_2810[1] = '\0';
    goto LAB_00451364;
  }
  iVar5 = strcmp(pcVar4,"add");
  if (iVar5 != 0) {
    iVar5 = strcmp(pcVar4,"del");
    if (iVar5 != 0) {
      iVar5 = strcmp(pcVar4,"mod");
      if (iVar5 != 0) goto LAB_00451330;
    }
  }
  iVar5 = strcmp(pcVar4,"del");
  if (iVar5 == 0) {
LAB_004513d8:
    if (iVar3 == 0) {
      iVar2 = 0x13;
      local_2820[0] = '{';
      local_2820[1] = '\"';
      local_2820[2] = 'e';
      local_2820[3] = 'r';
      local_2810[0] = '!';
      local_2810[1] = '\"';
      local_2810[2] = '}';
      local_2810[3] = '\0';
      local_281c[0] = 'r';
      local_281c[1] = '\"';
      local_281c[2] = ':';
      local_281c[3] = '\"';
      local_2818[0] = 'i';
      local_2818[1] = 'd';
      local_2818[2] = ' ';
      local_2818[3] = 'e';
      local_2814[0] = 'r';
      local_2814[1] = 'r';
      local_2814[2] = 'o';
      local_2814[3] = 'r';
      goto LAB_00451364;
    }
    uVar1 = J_atoi(iVar3);
    iVar3 = thd_group_del(uVar1);
    if (iVar3 == -1) goto LAB_0045154c;
    if (iVar3 == 0) goto LAB_00451410;
  }
  else {
    iVar5 = strcmp(pcVar4,"mod");
    if (iVar5 == 0) goto LAB_004513d8;
LAB_00451410:
    iVar3 = strcmp(pcVar4,"add");
    if (iVar3 != 0) {
      iVar3 = strcmp(pcVar4,"mod");
      if (iVar3 != 0) goto LAB_00451470;
    }
    if (iVar2 == 0) {
      iVar2 = 0x15;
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
      local_2814[1] = 'e';
      local_2814[2] = 'r';
      local_2814[3] = 'r';
      local_2810[0] = 'o';
      local_2810[1] = 'r';
      local_2810[2] = '!';
      local_2810[3] = '\"';
      local_280c[0] = '}';
      local_280c[1] = '\0';
      goto LAB_00451364;
    }
    iVar3 = thd_group_add(iVar2,0);
    if (iVar3 == -1) {
LAB_0045154c:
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
      local_2810[0] = 'f';
      local_2810[1] = 'a';
      local_2810[2] = 'l';
      local_2810[3] = 's';
      local_280c[0] = 'e';
      local_280c[1] = '!';
      local_280c[2] = '\"';
      local_280c[3] = '}';
      goto LAB_00451364;
    }
    if (iVar3 == 0) {
LAB_00451470:
      iVar2 = thd_group_get(local_2820,0x2800);
      if (iVar2 == 0) {
        pcVar4 = "";
      }
      else {
        pcVar4 = local_2820;
      }
      jhl_parm_set("thd_group",pcVar4);
      jhl_parm_commit();
      thd_group_data(param_1);
      return;
    }
  }
  if (iVar3 - 1U < 0x38) {
    pcVar4 = *(char **)(jhlret_err_str + iVar3 * 4);
    if (pcVar4 == (char *)0x0) goto LAB_00451544;
  }
  else {
LAB_00451544:
    pcVar4 = "not find err!";
  }
  iVar2 = sprintf(local_2820,"{\"err\":\"%s\"}",pcVar4);
LAB_00451364:
  httpd_cgi_ret(param_1,local_2820,iVar2,4);
  return;
}

