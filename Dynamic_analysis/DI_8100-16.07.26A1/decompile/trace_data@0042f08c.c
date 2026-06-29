/* 
 * Function: trace_data 
 * Address: 0x42f08c 
 * Callers: 0x42f2ac(trace_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void trace_data(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  size_t sVar3;
  undefined4 local_2810;
  undefined4 local_280c;
  undefined4 local_2808;
  undefined4 local_2804;
  undefined1 local_2800;
  undefined1 auStack_1420 [5000];
  char acStack_98 [128];
  
  iVar1 = httpd_get_parm(param_1,&DAT_005826f0);
  if (iVar1 != 0) {
    iVar1 = J_atoi(iVar1);
    if (0 < iVar1) {
      sprintf(acStack_98,"/tmp/trace_%d",iVar1);
      iVar2 = f_read(acStack_98,auStack_1420,5000);
      auStack_1420[iVar2] = 0;
      iVar1 = kill(iVar1,0);
      if (iVar1 == 0) {
        local_2810 = 0x7465727b;
        local_2808 = 0x67736d2c;
        local_280c = 0x2730273a;
        local_2804 = CONCAT13(local_2804._3_1_,0x273a);
      }
      else {
        local_280c = 0x2731273a;
        local_2808 = 0x67736d2c;
        local_2810 = 0x7465727b;
        local_2804 = CONCAT13(local_2804._3_1_,0x273a);
        unlink(acStack_98);
      }
      get_json_data_safe(auStack_1420,(int)&local_2804 + 2);
      strcat((char *)&local_2810,"\'}");
      sVar3 = strlen((char *)&local_2810);
      httpd_cgi_ret(param_1,&local_2810,sVar3,4);
      return;
    }
  }
  local_2810 = 0x7465727b;
  local_280c = 0x2731273a;
  local_2804 = 0x7d27273a;
  local_2800 = 0;
  local_2808 = 0x67736d2c;
  httpd_cgi_ret(param_1,&local_2810,0x10,4);
  return;
}

