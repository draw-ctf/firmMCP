/* 
 * Function: jingx_data 
 * Address: 0x445320 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4322b4(get_wans_data) 
 */

void jingx_data(undefined4 param_1)

{
  char *__s;
  int iVar1;
  int iVar2;
  char local_2838 [2];
  char local_2836;
  undefined1 auStack_2830 [10240];
  undefined2 *local_30;
  char *local_2c;
  char *local_28;
  undefined2 *local_24;
  undefined *local_20;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    jhl_parm_get("jingx2",auStack_2830,0x2800);
    split_string(auStack_2830,0x3c,&local_30,5);
    if (local_30 == (undefined2 *)0x0) {
      local_30 = &DAT_00584bf0;
    }
    if (local_2c == (char *)0x0) {
      local_2c = "all";
    }
    if (local_28 == (char *)0x0) {
      local_28 = "192.168.1.2";
    }
    if (local_24 == (undefined2 *)0x0) {
      local_24 = &DAT_00584bf0;
    }
    if (local_20 == (undefined *)0x0) {
      local_20 = &DAT_00584a90;
    }
    iVar1 = sprintf(__s,
                    "{\"en\":%s,\"fx\":\"%s\",\"ip\":\"%s\",\"type\":\"%s\",\"outdev\":\"%s\",\"wans\":"
                    ,local_30,local_2c,local_28,local_24,local_20);
    iVar2 = get_wans_data(__s + iVar1,0x100000 - iVar1);
    __s[iVar1 + iVar2] = '}';
    (__s + iVar1 + iVar2)[1] = '\0';
    httpd_cgi_ret(param_1,__s,iVar1 + iVar2 + 1,8);
    return;
  }
  local_2838[0] = '{';
  local_2838[1] = '}';
  local_2836 = '\0';
  httpd_cgi_ret(param_1,local_2838,2,4);
  return;
}

