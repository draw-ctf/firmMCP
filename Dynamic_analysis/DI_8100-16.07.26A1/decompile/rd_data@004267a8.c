/* 
 * Function: rd_data 
 * Address: 0x4267a8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4266b4(tg_url_get) 
 */

void rd_data(undefined4 param_1)

{
  char *__s1;
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char local_318 [512];
  undefined1 auStack_118 [256];
  
  __s1 = (char *)httpd_get_parm(param_1,"t");
  uVar4 = 0;
  iVar1 = httpd_get_parm(param_1,"i");
  iVar2 = httpd_get_parm(param_1,&DAT_00580c54);
  if (iVar1 != 0) {
    uVar4 = J_atoi(iVar1);
  }
  uVar3 = 0;
  if (iVar2 != 0) {
    uVar3 = J_atoi(iVar2);
  }
  builtin_strncpy(local_318,"{ }",4);
  iVar1 = strcmp(__s1,"tg");
  if ((iVar1 == 0) || (iVar1 = strcmp(__s1,"msg"), iVar1 == 0)) {
    iVar1 = tg_url_get(auStack_118,0x100,uVar4,uVar3);
    if (iVar1 != 0) {
      iVar1 = sprintf(local_318,"{\"u\":\"%s\" }",auStack_118);
      httpd_cgi_ret(param_1,local_318,iVar1,4);
      return;
    }
  }
  httpd_cgi_ret(param_1,local_318,3,4);
  return;
}

