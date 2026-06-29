/* 
 * Function: msg_data 
 * Address: 0x443a48 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x443490(__hi_msg_find) 
 */

void msg_data(int param_1)

{
  int iVar1;
  char *__s1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  char acStack_810 [1024];
  undefined4 local_410;
  undefined4 local_40c;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined1 local_3f8;
  
  iVar4 = *(int *)(param_1 + 0x1924c);
  iVar1 = httpd_get_parm(param_1,"i");
  __s1 = (char *)httpd_get_parm(param_1,"t");
  if ((__s1 == (char *)0x0) || (iVar2 = strcmp(__s1,"ddate"), iVar2 != 0)) {
    if ((iVar1 != 0) && (iVar1 = J_atoi(iVar1), iVar1 != 0)) {
      iVar4 = iVar1;
    }
    iVar4 = __hi_msg_find(iVar4);
    if (iVar4 == 0) {
      iVar4 = sprintf(acStack_810,"{msg:\'%s\'}",&DAT_005848ac);
      httpd_cgi_ret(param_1,acStack_810,iVar4,4);
      return;
    }
    puVar3 = (undefined4 *)(iVar4 + 0x10);
  }
  else {
    puVar3 = &local_410;
    jhl_parm_get("rzglMsg",puVar3,0x400);
    if ((char)local_410 == '\0') {
      local_410 = 0xc4b5e3c4;
      local_3f8 = 0;
      local_40c = 0xc5bacad5;
      local_408 = 0xbdb5ecbf;
      local_404 = 0xcbc1dac6;
      local_400 = 0xbdebc72c;
      local_3fc = 0x21d1b7c9;
    }
  }
  iVar4 = sprintf(acStack_810,"{msg:\'%s\'}",puVar3);
  httpd_cgi_ret(param_1,acStack_810,iVar4,4);
  return;
}

