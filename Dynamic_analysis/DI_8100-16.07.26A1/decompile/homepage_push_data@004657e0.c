/* 
 * Function: homepage_push_data 
 * Address: 0x4657e0 
 * Callers: 0x465938(FUN_00465938) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void homepage_push_data(undefined4 param_1)

{
  int iVar1;
  undefined1 auStack_1028 [2048];
  undefined4 local_828;
  undefined4 local_824;
  undefined4 local_820;
  undefined4 local_81c;
  undefined4 local_818;
  char local_810 [2];
  char local_80e;
  
  memset(auStack_1028,0,0x800);
  memset(local_810,0,0x800);
  jhl_parm_get_def("homepage_push_new",auStack_1028,0x800);
  iVar1 = split_string(auStack_1028,0x7c,&local_828,5);
  if (iVar1 < 5) {
    local_80e = '\0';
    local_810[0] = '{';
    local_810[1] = '}';
    httpd_cgi_ret(param_1,local_810,2,4);
    return;
  }
  iVar1 = sprintf(local_810,"{en:\'%s\',log:\'%s\',url:\'%s\',ips:\'%s\',time:\'%s\'}",local_828,
                  local_824,local_81c,local_820,local_818);
  httpd_cgi_ret(param_1,local_810,iVar1,4);
  return;
}

