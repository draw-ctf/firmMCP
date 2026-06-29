/* 
 * Function: qj_data 
 * Address: 0x444fd0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void qj_data(undefined4 param_1)

{
  char *__s;
  int iVar1;
  char local_430 [2];
  char local_42e;
  undefined1 auStack_428 [1024];
  undefined *local_28;
  undefined2 *local_24;
  undefined2 *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  __s = (char *)mem_malloc(0x400);
  if (__s != (char *)0x0) {
    jhl_parm_get("qjBase",auStack_428,0x400);
    local_28 = (undefined *)0x0;
    local_24 = (undefined2 *)0x0;
    local_20 = (undefined2 *)0x0;
    local_1c = 0;
    local_18 = 0;
    split_string(auStack_428,0x3c,&local_28,3);
    if (local_28 == (undefined *)0x0) {
      local_28 = &DAT_0057e6cc;
    }
    if (local_24 == (undefined2 *)0x0) {
      local_24 = &DAT_00584bf0;
    }
    if (local_20 == (undefined2 *)0x0) {
      local_20 = &DAT_00584bf0;
    }
    iVar1 = sprintf(__s,"{en:\'%s\',val:%s,id:%s}",local_28,local_24,local_20);
    httpd_cgi_ret(param_1,__s,iVar1,8);
    return;
  }
  local_42e = '\0';
  local_430[0] = '{';
  local_430[1] = '}';
  httpd_cgi_ret(param_1,local_430,2,4);
  return;
}

