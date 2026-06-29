/* 
 * Function: pppoe_list_opt_asp 
 * Address: 0x446c48 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4467b4(pppoe_list_data), 0x446ba4(pppoe_opt) 
 */

void pppoe_list_opt_asp(undefined4 param_1)

{
  undefined2 uVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  char local_2810 [4];
  char local_280c [4];
  char local_2808 [4];
  char local_2804 [4];
  char local_2800 [4];
  char local_27fc [2];
  char local_27fa;
  
  iVar2 = httpd_get_parm(param_1,"s");
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar3 == (char *)0x0) {
LAB_00446cbc:
    pcVar3 = "{err:\'not opt\'}";
    local_2804[0] = 't';
    local_2804[1] = '\'';
    local_2804[2] = '}';
    local_2804[3] = '\0';
  }
  else {
    iVar4 = strcmp(pcVar3,"del");
    if (iVar4 != 0) goto LAB_00446cbc;
    if (iVar2 != 0) {
      uVar1 = J_atoi(iVar2);
      iVar2 = pppoe_opt(0,uVar1);
      if (iVar2 == -1) {
        iVar2 = 0x16;
        local_2810[0] = '{';
        local_2810[1] = 'e';
        local_2810[2] = 'r';
        local_2810[3] = 'r';
        local_27fa = '\0';
        local_280c[0] = ':';
        local_280c[1] = '\'';
        local_280c[2] = 's';
        local_280c[3] = 'e';
        local_2808[0] = 't';
        local_2808[1] = '_';
        local_2808[2] = 'o';
        local_2808[3] = 'p';
        local_2804[0] = 't';
        local_2804[1] = ' ';
        local_2804[2] = 'f';
        local_2804[3] = 'a';
        local_2800[0] = 'l';
        local_2800[1] = 's';
        local_2800[2] = 'e';
        local_2800[3] = '!';
        local_27fc[0] = '\'';
        local_27fc[1] = '}';
        goto LAB_00446ce8;
      }
      if (iVar2 == 0) {
        pppoe_list_data(param_1);
        return;
      }
      if (iVar2 - 1U < 0x38) {
        pcVar3 = *(char **)(jhlret_err_str + iVar2 * 4);
        if (pcVar3 == (char *)0x0) goto LAB_00446dbc;
      }
      else {
LAB_00446dbc:
        pcVar3 = "not find err!";
      }
      iVar2 = sprintf(local_2810,"{err:\'%s\'}",pcVar3);
      goto LAB_00446ce8;
    }
    pcVar3 = "{err:\'not sid\'}";
    local_2804[0] = 'd';
    local_2804[1] = '\'';
    local_2804[2] = '}';
    local_2804[3] = '\0';
  }
  local_2810[0] = '{';
  local_2810[1] = 'e';
  local_2810[2] = 'r';
  local_2810[3] = 'r';
  iVar2 = 0xf;
  local_280c = *(char (*) [4])(pcVar3 + 4);
  local_2808 = *(char (*) [4])(pcVar3 + 8);
LAB_00446ce8:
  httpd_cgi_ret(param_1,local_2810,iVar2,4);
  return;
}

