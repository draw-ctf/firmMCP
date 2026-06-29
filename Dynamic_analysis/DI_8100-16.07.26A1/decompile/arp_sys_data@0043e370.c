/* 
 * Function: arp_sys_data 
 * Address: 0x43e370 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void arp_sys_data(undefined4 param_1)

{
  char *__s;
  char *__src;
  int iVar1;
  char local_138 [2];
  char local_136;
  char acStack_130 [256];
  undefined *local_30;
  undefined *local_2c;
  undefined *local_28;
  undefined2 *local_24;
  undefined2 *local_20;
  undefined *local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  __s = (char *)mem_malloc(0x400);
  if (__s != (char *)0x0) {
    __src = (char *)jhl_nv_get_def("arp_sys");
    strncpy(acStack_130,__src,0x100);
    local_30 = (undefined *)0x0;
    local_2c = (undefined *)0x0;
    local_28 = (undefined *)0x0;
    local_24 = (undefined2 *)0x0;
    local_20 = (undefined2 *)0x0;
    local_1c = (undefined *)0x0;
    local_18 = 0;
    local_14 = 0;
    split_string(acStack_130,0x3c,&local_30,6);
    if (local_30 == (undefined *)0x0) {
      local_30 = &DAT_0057e6cc;
    }
    if (local_2c == (undefined *)0x0) {
      local_2c = &DAT_0057e6cc;
    }
    if (local_28 == (undefined *)0x0) {
      local_28 = &DAT_0057e6cc;
    }
    if (local_24 == (undefined2 *)0x0) {
      local_24 = &DAT_00584bf0;
    }
    if (local_20 == (undefined2 *)0x0) {
      local_20 = &DAT_00584bf0;
    }
    if (local_1c == (undefined *)0x0) {
      local_1c = &DAT_00583e70;
    }
    iVar1 = sprintf(__s,
                    "{\"notify\":\"%s\",\"check\":\"%s\",\"notify_tm\":\"%s\",\"check_tm\":\"%s\",\"zn_jb\":\"%s\"}"
                    ,local_2c,local_28,local_24,local_20,local_1c);
    httpd_cgi_ret(param_1,__s,iVar1,8);
    return;
  }
  local_138[0] = '{';
  local_138[1] = '}';
  local_136 = '\0';
  httpd_cgi_ret(param_1,local_138,2,4);
  return;
}

