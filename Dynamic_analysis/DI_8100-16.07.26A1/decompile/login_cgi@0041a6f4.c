/* 
 * Function: login_cgi 
 * Address: 0x41a6f4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x416954(httpd_cgi_user_check), 0x416d14(httpd_cgi_user_check_admin) 
 */

void login_cgi(int param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  time_t tVar4;
  int iVar5;
  char acStack_418 [1024];
  undefined1 auStack_18 [4];
  undefined4 local_14;
  
  local_14 = 0;
  pcVar1 = (char *)httpd_get_parm(param_1,"user");
  iVar5 = 0;
  pcVar2 = (char *)httpd_get_parm(param_1,"password");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  iVar3 = httpd_cgi_user_check(pcVar1,pcVar2,auStack_18,&local_14);
  if (iVar3 < 1) {
    if (iVar3 == 0) {
      iVar5 = sprintf(acStack_418,
                      "<html><head><script type=\'text/javascript\'>function init(){window.open(\'%s\',\'_self\');}</script></head><body onLoad=\'init();\'></body></html>"
                      ,"/login.html?flag=0");
      httpd_cgi_ret(param_1,acStack_418,iVar5,4);
      return;
    }
    if (iVar3 != -1) goto LAB_0041a7bc;
    tVar4 = httpd_cgi_user_check_admin();
    pcVar1 = 
    "<html><head><script type=\'text/javascript\'>function init(){window.open(\'%s?flag2=%s\',\'_self\');}</script></head><body onLoad=\'init();\'></body></html>"
    ;
    pcVar2 = "/login.html";
  }
  else {
    tVar4 = time((time_t *)0x0);
    pcVar1 = 
    "<html><head><script type=\'text/javascript\'>function init(){window.open(\'%s?_%lu\',\'_self\');}</script></head><body onLoad=\'init();\'></body></html>"
    ;
    pcVar2 = "index.htm";
  }
  iVar5 = sprintf(acStack_418,pcVar1,pcVar2,tVar4);
LAB_0041a7bc:
  if (0 < iVar3) {
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x1000;
  }
  httpd_cgi_ret(param_1,acStack_418,iVar5,4);
  return;
}

