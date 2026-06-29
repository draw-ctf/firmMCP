/* 
 * Function: wanll_tu_data 
 * Address: 0x4330cc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void wanll_tu_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char cVar3;
  char local_418 [12];
  char local_40c [8];
  char local_404 [4];
  char local_400;
  char local_3f8;
  undefined4 local_3f0;
  undefined4 local_3ec;
  undefined4 local_3e0;
  undefined4 local_3dc;
  undefined4 local_3d8;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3c8;
  undefined4 local_3c4;
  undefined4 local_3c0;
  undefined4 local_398;
  undefined4 local_394;
  undefined4 local_390;
  undefined4 local_388;
  undefined4 local_384;
  undefined4 local_380;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"iface");
  cVar3 = '\x02';
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"all");
    cVar3 = '\0';
    if (iVar2 != 0) {
      iVar2 = J_atoi(pcVar1);
      cVar3 = (iVar2 < 100) + (char)iVar2;
      pcVar1 = (char *)mem_malloc(0x19000);
      goto joined_r0x004332f4;
    }
  }
  pcVar1 = (char *)mem_malloc(0x19000);
joined_r0x004332f4:
  if (pcVar1 != (char *)0x0) {
    memset(local_418,0,0x400);
    local_418[0] = '\x0e';
    local_418[1] = '\0';
    local_418[2] = '\0';
    local_418[3] = '\0';
    local_40c[0] = '\x04';
    local_40c[1] = '\0';
    local_40c[2] = '\0';
    local_40c[3] = '\0';
    local_418[4] = -0x50;
    local_418[5] = '\0';
    local_418[6] = '\0';
    local_418[7] = '\0';
    local_3f8 = cVar3;
    iVar2 = jianhl_order_opt_fun(local_418,0xb0);
    if (iVar2 == 0) {
      iVar2 = sprintf(pcVar1,
                      "{\"totup\":%llu,\"totqup\":%llu,\"totupk\":%lu,\"totqupk\":%lu,\"totdw\":%llu,\"totqdw\":%llu,\"totdwk\":%lu,\"totqdwk\":%lu,\"zup\":%lu,\"zdw\":%lu,\"qzup\":%lu,\"qzdw\":%lu}"
                      ,local_3d8,local_3d4,local_398,local_394,local_3d0,local_390,local_3c8,
                      local_3c4,local_388,local_384,local_3c0,local_380,local_3f0,local_3ec,
                      local_3e0,local_3dc);
    }
    else {
      iVar2 = 0x17;
      builtin_strncpy(pcVar1,"{\"err\":\"get_opt false\"}",0x18);
    }
    httpd_cgi_ret(param_1,pcVar1,iVar2,8);
    return;
  }
  local_418[0] = '{';
  local_418[1] = '\"';
  local_418[2] = 'e';
  local_418[3] = 'r';
  local_418[4] = 'r';
  local_418[5] = '\"';
  local_418[6] = ':';
  local_418[7] = '\"';
  local_40c[0] = 'm';
  local_40c[1] = 'a';
  local_40c[2] = 'l';
  local_40c[3] = 'l';
  local_400 = '\0';
  local_418[8] = 'm';
  local_418[9] = 'e';
  local_418[10] = 'm';
  local_418[0xb] = '_';
  local_40c[4] = 'o';
  local_40c[5] = 'c';
  local_40c[6] = ' ';
  local_40c[7] = 'e';
  local_404[0] = 'r';
  local_404[1] = 'r';
  local_404[2] = '\"';
  local_404[3] = '}';
  httpd_cgi_ret(param_1,local_418,0x18,4);
  return;
}

