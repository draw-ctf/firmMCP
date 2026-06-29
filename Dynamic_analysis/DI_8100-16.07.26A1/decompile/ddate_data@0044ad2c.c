/* 
 * Function: ddate_data 
 * Address: 0x44ad2c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void ddate_data(undefined4 param_1)

{
  char *__s;
  int iVar1;
  char local_620 [2];
  char local_61e;
  undefined4 local_618;
  undefined4 local_614;
  undefined4 local_610;
  undefined4 local_60c;
  undefined4 local_608;
  undefined4 local_604;
  undefined1 local_600;
  undefined2 local_218 [256];
  
  __s = (char *)mem_malloc(0x800);
  if (__s != (char *)0x0) {
    jhl_parm_get("rzglMsg",&local_618,0x400);
    jhl_parm_get("rzglLx",local_218,0x200);
    if ((char)local_618 == '\0') {
      local_600 = 0;
      local_618 = 0xc4b5e3c4;
      local_610 = 0xbdb5ecbf;
      local_614 = 0xc5bacad5;
      local_60c = 0xcbc1dac6;
      local_608 = 0xbdebc72c;
      local_604 = 0x21d1b7c9;
    }
    if ((char)local_218[0] == '\0') {
      local_218[0] = 0x20;
    }
    iVar1 = sprintf(__s,"{msg:\'%s\',lx:\'%s\'}",&local_618,local_218);
    httpd_cgi_ret(param_1,__s,iVar1,8);
    return;
  }
  local_61e = '\0';
  local_620[0] = '{';
  local_620[1] = '}';
  httpd_cgi_ret(param_1,local_620,2,4);
  return;
}

