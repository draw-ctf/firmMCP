/* 
 * Function: usb_3g_connect_asp 
 * Address: 0x4564c8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void usb_3g_connect_asp(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  code *pcVar4;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined1 local_1fc;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"act");
  if ((pcVar1 != (char *)0x0) && (iVar2 = jhl_get_3g_iface(), -1 < iVar2)) {
    iVar3 = strcmp(pcVar1,"stop");
    pcVar4 = jhl_stop_3g;
    if (iVar3 == 0) {
LAB_004565e4:
      (*pcVar4)(iVar2);
      local_210 = 0x6572227b;
      local_20c = 0x303a2274;
      local_204 = 0x223a2267;
      local_1fc = 0;
      local_208 = 0x736d222c;
      local_200 = 0x7d226b6f;
      httpd_cgi_ret(param_1,&local_210,0x14,4);
      return;
    }
    iVar3 = strcmp(pcVar1,"restart");
    if (iVar3 == 0) {
      pcVar1 = (char *)nvram_get("wan_3g_connect_mode");
      if (pcVar1 == (char *)0x0) {
        pcVar1 = "";
      }
      iVar3 = memcmp(pcVar1,"manual",6);
      pcVar4 = jhl_start_3g;
      if (iVar3 == 0) goto LAB_004565e4;
    }
  }
  local_210 = 0x6572227b;
  local_20c = 0x303a2274;
  local_204 = 0x223a2267;
  local_1fc = 0;
  local_208 = 0x736d222c;
  local_200 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_210,0x14,4);
  return;
}

