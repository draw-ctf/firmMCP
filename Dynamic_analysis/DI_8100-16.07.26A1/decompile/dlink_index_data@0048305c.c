/* 
 * Function: dlink_index_data 
 * Address: 0x48305c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40e7c4(get_sys_time), 0x40f5f4(httpd_cgi_ret) 
 */

void dlink_index_data(undefined4 param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  char acStack_298 [512];
  undefined1 auStack_98 [128];
  
  uVar1 = sq_file_get_dq();
  uVar5 = 0;
  uVar2 = time((time_t *)0x0);
  if (uVar2 < 0x54ccfc00) {
    iVar4 = httpd_get_parm(param_1,"tm");
    if (iVar4 != 0) {
      uVar3 = J_atoi(iVar4);
      set_systime(uVar3);
    }
  }
  if ((uVar1 != 0) && (uVar1 < wayos_version_time)) {
    uVar5 = 1;
  }
  sq_file_get_id(auStack_98,0x80);
  uVar3 = get_sys_time();
  iVar4 = sprintf(acStack_298,
                  "{mode:\'%s\',vs:\'%s%s\' ,vst:\'%u\' ,tit:\'%s\' ,st:\'1\',sq:\'%d\',mfvs:\'%d\',sq_ver:\'%s\'}"
                  ,&DAT_0057e068,"DI-8100-",wayos_version,uVar3,&DAT_0058da40,uVar5,0,auStack_98);
  httpd_cgi_ret(param_1,acStack_298,iVar4,4);
  return;
}

