/* 
 * Function: FUN_0047cbd0 
 * Address: 0x47cbd0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0047cbd0(undefined4 param_1)

{
  char *__s1;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  undefined4 local_224;
  undefined4 local_220;
  undefined1 local_21c;
  undefined4 local_30;
  char *local_2c;
  
  __s1 = (char *)httpd_get_parm(param_1,"WdsEnable");
  local_30 = httpd_get_parm(param_1,"WdsPhyMode");
  uVar1 = httpd_get_parm(param_1,"WdsEncrypType");
  uVar2 = httpd_get_parm(param_1,"Wds0Key");
  uVar3 = httpd_get_parm(param_1,"Wds1Key");
  uVar4 = httpd_get_parm(param_1,"Wds2Key");
  uVar5 = httpd_get_parm(param_1,"Wds3Key");
  local_2c = (char *)httpd_get_parm(param_1,"WdsList");
  nvram_set("WdsEnable",__s1);
  iVar6 = strcmp(__s1,"0");
  if ((iVar6 != 0) && (iVar6 = strcmp(__s1,"1"), iVar6 != 0)) {
    nvram_set("ApCliEnable",&DAT_00584bf0);
    nvram_set("WdsPhyMode",local_30);
    nvram_set("WdsEncrypType",uVar1);
    nvram_set("Wds0Key",uVar2);
    nvram_set("Wds1Key",uVar3);
    nvram_set("Wds2Key",uVar4);
    nvram_set("Wds3Key",uVar5);
    iVar6 = strcmp(__s1,"2");
    if (((iVar6 == 0) || (iVar6 = strcmp(__s1,"3"), iVar6 == 0)) && (*local_2c != '\0')) {
      nvram_set("WdsList",local_2c);
    }
  }
  jhl_parm_commit();
  restart_wlan();
  local_230 = 0x6572227b;
  local_22c = 0x303a2274;
  local_224 = 0x223a2267;
  local_21c = 0;
  local_228 = 0x736d222c;
  local_220 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_230,0x14,4);
  return;
}

