/* 
 * Function: public3_js 
 * Address: 0x46ea04 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x46e980(jhl_shibie_module_get_state) 
 */

void public3_js(int param_1)

{
  char *__s;
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  char local_110 [4];
  char local_10c [4];
  char local_108 [4];
  char local_104 [4];
  char local_100 [4];
  char local_fc [2];
  char local_fa;
  
  memset(local_110,0,0x100);
  __s = (char *)mem_malloc(0x316a0);
  if (__s == (char *)0x0) {
    local_fa = '\0';
    local_10c[0] = ':';
    local_10c[1] = '\'';
    local_10c[2] = 'm';
    local_10c[3] = 'e';
    local_108[0] = 'm';
    local_108[1] = '_';
    local_108[2] = 'm';
    local_108[3] = 'a';
    local_104[0] = 'l';
    local_104[1] = 'l';
    local_104[2] = 'o';
    local_104[3] = 'c';
    local_100[0] = ' ';
    local_100[1] = 'e';
    local_100[2] = 'r';
    local_100[3] = 'r';
    local_110[0] = '{';
    local_110[1] = 'e';
    local_110[2] = 'r';
    local_110[3] = 'r';
    local_fc[0] = '\'';
    local_fc[1] = '}';
    httpd_cgi_ret(param_1,local_110,0x16,4);
    return;
  }
  iVar1 = jhl_shibie_module_get_state();
  uVar2 = 1;
  pcVar3 = "";
  if (iVar1 < 1) {
    uVar2 = 2;
    pcVar3 = &DAT_00589214;
  }
  iVar1 = sprintf(__s,
                  "var VPNCLIENT_PORT = 100;\r\nvar JHL_SHIBIE_ENABLE = %d;\r\nvar JHL_SHIBIE_ALERT = \"%s\";\r\nvar JHL_ROUTER_MODEL = \"DI-8100\";\r\n"
                  ,uVar2,pcVar3);
  *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x8000;
  httpd_cgi_ret(param_1,__s,iVar1,8);
  return;
}

