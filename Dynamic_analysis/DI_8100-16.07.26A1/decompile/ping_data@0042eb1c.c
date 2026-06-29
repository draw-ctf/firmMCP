/* 
 * Function: ping_data 
 * Address: 0x42eb1c 
 * Callers: 0x42ed4c(ping_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void ping_data(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  size_t sVar3;
  undefined4 local_2810;
  undefined4 local_280c;
  undefined4 local_2808;
  undefined4 local_2804;
  undefined4 local_2800;
  undefined1 local_27fc;
  undefined1 auStack_1420 [5000];
  char acStack_98 [128];
  
  iVar1 = httpd_get_parm(param_1,&DAT_005826f0);
  if (iVar1 != 0) {
    iVar1 = J_atoi(iVar1);
    if (0 < iVar1) {
      sprintf(acStack_98,"/tmp/ping_%d",iVar1);
      iVar2 = f_read(acStack_98,auStack_1420,5000);
      auStack_1420[iVar2] = 0;
      iVar1 = kill(iVar1,0);
      if (iVar1 == 0) {
        local_2810 = 0x6572227b;
        local_280c = 0x223a2274;
        local_2808 = 0x222c2230;
        local_2804 = 0x2267736d;
        local_2800 = CONCAT13(local_2800._3_1_,0x223a);
      }
      else {
        local_2810 = 0x6572227b;
        local_280c = 0x223a2274;
        local_2808 = 0x222c2231;
        local_2804 = 0x2267736d;
        local_2800 = CONCAT13(local_2800._3_1_,0x223a);
        unlink(acStack_98);
      }
      get_json_data_safe(auStack_1420,(int)&local_2800 + 2);
      strcat((char *)&local_2810,"\"}");
      sVar3 = strlen((char *)&local_2810);
      httpd_cgi_ret(param_1,&local_2810,sVar3,4);
      return;
    }
  }
  local_2810 = 0x6572227b;
  local_280c = 0x223a2274;
  local_2804 = 0x2267736d;
  local_27fc = 0;
  local_2808 = 0x222c2231;
  local_2800 = 0x7d22223a;
  httpd_cgi_ret(param_1,&local_2810,0x14,4);
  return;
}

