/* 
 * Function: jingx_asp 
 * Address: 0x4454f4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void jingx_asp(undefined4 param_1)

{
  char *__s1;
  char *pcVar1;
  undefined4 uVar2;
  undefined2 *puVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 local_420;
  undefined4 local_41c;
  undefined4 local_418;
  undefined4 local_414;
  undefined4 local_410;
  undefined1 local_40c;
  
  __s1 = (char *)httpd_get_parm(param_1,"en");
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_00584ad8);
  uVar2 = httpd_get_parm(param_1,&DAT_00582880);
  puVar3 = (undefined2 *)httpd_get_parm(param_1,"type");
  puVar4 = (undefined *)httpd_get_parm(param_1,"outdev");
  if ((__s1 == (char *)0x0) || (iVar5 = strcmp(__s1,"1"), iVar5 != 0)) {
    __s1 = "0";
  }
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "all";
  }
  if (puVar3 == (undefined2 *)0x0) {
    puVar3 = &DAT_00584bf0;
  }
  if (puVar4 == (undefined *)0x0) {
    puVar4 = &DAT_00584a90;
  }
  sprintf((char *)&local_420,"%s<%s<%s<%s<%s",__s1,pcVar1,uVar2,puVar3,puVar4);
  jhl_parm_set("jingx2",&local_420);
  jingx_do(0xffffffff,0);
  local_420 = 0x6572227b;
  local_40c = 0;
  local_41c = 0x303a2274;
  local_418 = 0x736d222c;
  local_414 = 0x223a2267;
  local_410 = 0x7d226b6f;
  jhl_parm_commit();
  httpd_cgi_ret(param_1,&local_420,0x14,4);
  return;
}

