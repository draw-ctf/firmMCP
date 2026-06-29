/* 
 * Function: notify_asp 
 * Address: 0x44dbfc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x44361c(hi_msg_state_set) 
 */

void notify_asp(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined1 local_200;
  
  iVar2 = *(int *)(param_1 + 0x1924c);
  iVar1 = httpd_get_parm(param_1,"i");
  if (iVar1 != 0) {
    iVar1 = J_atoi(iVar1);
    if (iVar1 != 0) {
      iVar2 = iVar1;
    }
  }
  hi_msg_state_set(iVar2,1,1);
  local_210 = 0x7465727b;
  local_20c = 0x6d2c303a;
  local_204 = 0x7d276b6f;
  local_200 = 0;
  local_208 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_210,0x10,4);
  return;
}

