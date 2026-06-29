/* 
 * Function: exec_wait_child_timeout 
 * Address: 0x42e930 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4175a4(httpd_exec_check_child) 
 */

void exec_wait_child_timeout(int param_1)

{
  int iVar1;
  ssize_t sVar2;
  char *pcVar3;
  char *__s;
  char *__buf;
  char local_2808 [4];
  char local_2804 [4];
  char local_2800 [4];
  char local_27fc [4];
  char local_27f8 [4];
  char local_27f4 [4];
  char local_27f0 [5080];
  char acStack_1418 [5104];
  undefined1 auStack_28 [8];
  
  iVar1 = httpd_exec_check_child(*(undefined4 *)(param_1 + 0x192b8),auStack_28);
  __buf = local_2808;
  if (iVar1 != 0) {
    sVar2 = read(*(int *)(param_1 + 0x192bc),__buf,5000);
    iVar1 = 0x1b;
    if (sVar2 < 1) {
      local_2808[0] = '{';
      local_2808[1] = 'r';
      local_2808[2] = 'e';
      local_2808[3] = 't';
      local_2804[0] = ':';
      local_2804[1] = '1';
      local_2804[2] = ',';
      local_2804[3] = 'm';
      local_2800[0] = 's';
      local_2800[1] = 'g';
      local_2800[2] = ':';
      local_2800[3] = '\'';
      local_27fc[0] = 'r';
      local_27fc[1] = 'e';
      local_27fc[2] = 'a';
      local_27fc[3] = 'd';
      local_27f8[0] = ' ';
      local_27f8[1] = 'f';
      local_27f8[2] = 'i';
      local_27f8[3] = 'l';
      local_27f0[0] = 'r';
      local_27f0[1] = '\'';
      local_27f0[2] = '}';
      local_27f0[3] = '\0';
      local_27f4[0] = 'e';
      local_27f4[1] = ' ';
      local_27f4[2] = 'e';
      local_27f4[3] = 'r';
    }
    else {
      __buf[sVar2] = '\0';
      pcVar3 = (char *)get_json_data_safe(__buf,acStack_1418);
      __s = acStack_1418;
      if (__buf != pcVar3) {
        __s = __buf;
      }
      iVar1 = sprintf(__s,"{ret:0,msg:\'%s\'}",pcVar3);
      __buf = __s;
    }
    close(*(int *)(param_1 + 0x192bc));
    *(undefined4 *)(param_1 + 0x192bc) = 0;
    httpd_cgi_ret(param_1,__buf,iVar1,4);
    return;
  }
  iVar1 = jiffies_get(jiffies_get);
  *(int *)(param_1 + 0x192a0) = param_1;
  *(code **)(param_1 + 0x1929c) = exec_wait_child_timeout;
  *(int *)(param_1 + 0x19298) = iVar1 + 1000;
  add_timer(param_1 + 0x19290);
  return;
}

