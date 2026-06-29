/* 
 * Function: msg_asp 
 * Address: 0x443920 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x443624(hi_msg_set) 
 */

void msg_asp(int param_1)

{
  int iVar1;
  char *__s1;
  int iVar2;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined1 local_208;
  
  iVar2 = *(int *)(param_1 + 0x1924c);
  iVar1 = httpd_get_parm(param_1,"i");
  __s1 = (char *)httpd_get_parm(param_1,"t");
  if (iVar1 != 0) {
    iVar1 = J_atoi(iVar1);
    if (iVar1 != 0) {
      iVar2 = iVar1;
    }
  }
  if (__s1 != (char *)0x0) {
    iVar1 = strcmp(__s1,"ddate");
    if (iVar1 == 0) goto LAB_004439e0;
  }
  hi_msg_set(iVar2,0);
LAB_004439e0:
  local_218 = 0x7465727b;
  local_208 = 0;
  local_214 = 0x6d2c303a;
  local_210 = 0x273a6773;
  local_20c = 0x7d276b6f;
  httpd_cgi_ret(param_1,&local_218,0x10,4);
  return;
}

