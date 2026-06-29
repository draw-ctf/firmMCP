/* 
 * Function: ip_position_asp 
 * Address: 0x43c508 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void ip_position_asp(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char acStack_3f0 [1000];
  
  uVar1 = httpd_get_parm(param_1,&DAT_00582880);
  iVar2 = sprintf(acStack_3f0,
                  "<script language=javaScript>window.onload=function(){if(typeof document.readyState == \'undefined\')document.readyState=\'complete\';}</script><script src=http://www.ip.cn/getip.php?action=queryip&ip_url=%s\'></script>"
                  ,uVar1);
  httpd_cgi_ret(param_1,acStack_3f0,iVar2,4);
  return;
}

