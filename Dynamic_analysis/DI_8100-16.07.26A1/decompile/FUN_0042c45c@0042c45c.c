/* 
 * Function: FUN_0042c45c 
 * Address: 0x42c45c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40e7c4(get_sys_time), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0042c45c(undefined4 param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  char acStack_210 [512];
  
  uVar6 = 0;
  uVar1 = sq_file_get_dq();
  uVar2 = time((time_t *)0x0);
  if (uVar2 < 0x54ccfc00) {
    iVar5 = httpd_get_parm(param_1,"tm");
    if (iVar5 != 0) {
      uVar3 = J_atoi(iVar5);
      set_systime(uVar3);
    }
  }
  if ((uVar1 != 0) && (uVar1 < wayos_version_time)) {
    uVar6 = 1;
  }
  uVar3 = get_sys_time();
  uVar4 = sq_file_get_state();
  iVar5 = sprintf(acStack_210,
                  "{vs:\'%s%s%s\',vst:\'%u\',tit:\'%s\',st:\'%d\',sq:\'%d\',mfvs:\'%d\',thirdsn:\'%s\'}"
                  ,"DI-8100-","",wayos_version,uVar3,index_title,uVar4,uVar6,0,"1");
  httpd_cgi_ret(param_1,acStack_210,iVar5,4);
  return;
}

