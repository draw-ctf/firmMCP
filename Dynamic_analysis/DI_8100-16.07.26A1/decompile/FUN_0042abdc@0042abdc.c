/* 
 * Function: FUN_0042abdc 
 * Address: 0x42abdc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x41bf98(start_wan_reconn_parm), 0x41c430(wan_webset) 
 */

void FUN_0042abdc(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 local_74;
  
  memset(&local_88,0,100);
  iVar1 = httpd_get_parm(param_1,"hotelname");
  iVar2 = httpd_get_parm(param_1,"doornum");
  iVar3 = httpd_get_parm(param_1,"phone");
  iVar4 = wan_webset(param_1);
  if (iVar1 != 0) {
    iVar5 = nvram_match_def("putian_hotelname",iVar1);
    if (iVar5 == 0) {
      nvram_set("putian_hotelname",iVar1);
      iVar4 = 1;
    }
  }
  if (iVar2 != 0) {
    iVar1 = nvram_match_def("putian_doornum",iVar2);
    if (iVar1 == 0) {
      nvram_set("putian_doornum",iVar2);
      iVar4 = 1;
    }
  }
  if (iVar3 == 0) {
LAB_0042acf0:
    if (iVar4 == 0) goto LAB_0042ad38;
  }
  else {
    iVar1 = nvram_match_def("putian_phone",iVar3);
    if (iVar1 != 0) goto LAB_0042acf0;
    nvram_set("putian_phone",iVar3);
  }
  nvram_set("putian_peizi_en","1");
  jhl_parm_commit();
  start_wan_reconn_parm();
LAB_0042ad38:
  local_88 = 0x6572227b;
  local_84 = 0x303a2274;
  local_7c = 0x223a2267;
  local_74 = 0;
  local_80 = 0x736d222c;
  local_78 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_88,0x14,4);
  return;
}

