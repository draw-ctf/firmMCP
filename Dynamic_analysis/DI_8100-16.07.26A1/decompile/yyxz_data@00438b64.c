/* 
 * Function: yyxz_data 
 * Address: 0x438b64 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void yyxz_data(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  char acStack_13b0 [5000];
  undefined4 local_28;
  uint local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  iVar1 = httpd_get_parm(param_1,"id");
  if (iVar1 == 0) {
    local_28 = 0x7a787979;
    local_24 = local_24 & 0xffffff00;
    iVar1 = nvram_get(&local_28,"yyxz_%s",0);
  }
  else {
    sprintf((char *)&local_28,"yyxz_%s");
    iVar1 = nvram_get(&local_28);
  }
  if (iVar1 != 0) {
    uVar2 = snprintf(acStack_13b0,5000,"{all:\'%s\'}",iVar1);
    uVar3 = 4999;
    if (uVar2 < 5000) {
      uVar3 = uVar2;
    }
    httpd_cgi_ret(param_1,acStack_13b0,uVar3,4);
    return;
  }
  uVar2 = snprintf(acStack_13b0,5000,"{all:\'%s\'}"," ");
  uVar3 = 4999;
  if (uVar2 < 5000) {
    uVar3 = uVar2;
  }
  httpd_cgi_ret(param_1,acStack_13b0,uVar3,4);
  return;
}

