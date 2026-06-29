/* 
 * Function: web_list_opt_asp 
 * Address: 0x448a1c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x44819c(ipdown_set), 0x448230(web_user_data) 
 */

void web_list_opt_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  char local_2810 [4];
  char local_280c [4];
  char local_2808 [4];
  char local_2804 [4];
  char local_2800 [4];
  char local_27fc [2];
  char local_27fa;
  
  iVar1 = httpd_get_parm(param_1,"s");
  pcVar2 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar2 != (char *)0x0) {
    iVar3 = strcmp(pcVar2,"del");
    if (iVar3 == 0) {
      if (iVar1 == 0) {
        iVar1 = 0xe;
        local_2810[0] = '{';
        local_2810[1] = 'e';
        local_2810[2] = 'r';
        local_2810[3] = 'r';
        local_280c[0] = ':';
        local_280c[1] = '\'';
        local_280c[2] = 'n';
        local_280c[3] = 'o';
        local_2808[0] = 't';
        local_2808[1] = ' ';
        local_2808[2] = 'i';
        local_2808[3] = 'p';
        local_2804[0] = '\'';
        local_2804[1] = '}';
        local_2804[2] = '\0';
        goto LAB_00448abc;
      }
      uVar4 = J_atoi(iVar1);
      iVar1 = ipdown_set(uVar4 >> 0x18 | uVar4 >> 8 & 0xff00 | (uVar4 & 0xff00) << 8 | uVar4 << 0x18
                        );
      if (iVar1 == -1) {
        iVar1 = 0x16;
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
        goto LAB_00448abc;
      }
      if (iVar1 == 0) {
        web_user_data(param_1);
        return;
      }
      if (iVar1 - 1U < 0x38) {
        pcVar2 = *(char **)(jhlret_err_str + iVar1 * 4);
        if (pcVar2 == (char *)0x0) goto LAB_00448bac;
      }
      else {
LAB_00448bac:
        pcVar2 = "not find err!";
      }
      iVar1 = sprintf(local_2810,"{err:\'%s\'}",pcVar2);
      goto LAB_00448abc;
    }
  }
  iVar1 = 0xf;
  local_2810[0] = '{';
  local_2810[1] = 'e';
  local_2810[2] = 'r';
  local_2810[3] = 'r';
  local_2804[0] = 't';
  local_2804[1] = '\'';
  local_2804[2] = '}';
  local_2804[3] = '\0';
  local_280c[0] = ':';
  local_280c[1] = '\'';
  local_280c[2] = 'n';
  local_280c[3] = 'o';
  local_2808[0] = 't';
  local_2808[1] = ' ';
  local_2808[2] = 'o';
  local_2808[3] = 'p';
LAB_00448abc:
  httpd_cgi_ret(param_1,local_2810,iVar1,4);
  return;
}

