/* 
 * Function: FUN_00420874 
 * Address: 0x420874 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x42b73c(jhl_gl_reboot_timer), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void FUN_00420874(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  char cVar4;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined2 local_1fc;
  undefined1 local_1fa;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"_reboot");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "0";
  }
  iVar2 = save_variables(param_1,0);
  if (iVar2 == 0) {
    uVar3 = resmsg_get();
    iVar2 = sprintf((char *)&local_210,"{ret:1,msg:\'%s\'}",uVar3);
    httpd_cgi_ret(param_1,&local_210,iVar2,4);
    return;
  }
  iVar2 = save_variables(param_1,1);
  if (iVar2 == 0) {
    cVar4 = '0';
  }
  else {
    jhl_parm_commit();
    cVar4 = *pcVar1;
    if (cVar4 == '1') {
      jhl_gl_reboot_timer(2000);
      cVar4 = *pcVar1;
    }
  }
  if (cVar4 != '1') {
    local_210 = 0x7465727b;
    local_20c = 0x7d303a;
    httpd_cgi_ret(param_1,&local_210,7,4);
    return;
  }
  local_210 = 0x7465727b;
  local_20c = 0x6d2c303a;
  local_204 = 0xc3d6e8c9;
  local_200 = 0xa6b9c9b3;
  local_1fa = 0;
  local_208 = 0x273a6773;
  local_1fc = 0x7d27;
  httpd_cgi_ret(param_1,&local_210,0x16,4);
  return;
}

