/* 
 * Function: ct_destroy_asp 
 * Address: 0x435a54 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void ct_destroy_asp(undefined4 param_1)

{
  char *__s;
  char *__nptr;
  int iVar1;
  char *pcVar2;
  uint uVar3;
  undefined4 uVar4;
  char local_238 [4];
  undefined4 local_234;
  char local_230 [4];
  char local_22c [4];
  uint local_228;
  int local_224;
  char local_220 [496];
  
  __s = (char *)httpd_get_parm(param_1,&DAT_005833fc);
  __nptr = (char *)httpd_get_parm(param_1,"type");
  iVar1 = httpd_get_parm(param_1,&DAT_00582d90);
  pcVar2 = (char *)mem_malloc(0x400);
  if (pcVar2 != (char *)0x0) {
    memset(local_238,0,0x200);
    local_238[0] = '\r';
    local_238[1] = '\0';
    local_238[2] = '\0';
    local_238[3] = '\0';
    local_22c[0] = '\a';
    local_22c[1] = '\0';
    local_22c[2] = '\0';
    local_22c[3] = '\0';
    local_234 = 0x200;
    if (__nptr != (char *)0x0) {
      local_224 = atoi(__nptr);
    }
    if (iVar1 != 0) {
      uVar3 = J_atoi(iVar1);
      local_228 = uVar3 >> 0x18 | uVar3 >> 8 & 0xff00 | (uVar3 & 0xff00) << 8 | uVar3 << 0x18;
    }
    if (__s != (char *)0x0) {
      sscanf(__s,"%lu",local_220);
    }
    iVar1 = jianhl_order_opt_fun(local_238,local_234);
    if (iVar1 == 0) {
      uVar4 = 2;
      pcVar2[2] = '\0';
      *pcVar2 = '{';
      pcVar2[1] = '}';
    }
    else {
      uVar4 = 0x16;
      builtin_strncpy(pcVar2,"{\"err:\"get_opt false\"}",0x17);
    }
    httpd_cgi_ret(param_1,pcVar2,uVar4,4);
    return;
  }
  local_238[0] = '{';
  local_238[1] = '\"';
  local_238[2] = 'e';
  local_238[3] = 'r';
  local_234._0_1_ = 'r';
  local_234._1_1_ = '\"';
  local_234._2_1_ = ':';
  local_234._3_1_ = '\"';
  local_22c[0] = 'm';
  local_22c[1] = 'a';
  local_22c[2] = 'l';
  local_22c[3] = 'l';
  local_220[0] = '\0';
  local_230[0] = 'm';
  local_230[1] = 'e';
  local_230[2] = 'm';
  local_230[3] = '_';
  local_228._0_1_ = 'o';
  local_228._1_1_ = 'c';
  local_228._2_1_ = ' ';
  local_228._3_1_ = 'e';
  local_224._0_1_ = 'r';
  local_224._1_1_ = 'r';
  local_224._2_1_ = '\"';
  local_224._3_1_ = '}';
  httpd_cgi_ret(param_1,local_238,0x18,4);
  return;
}

