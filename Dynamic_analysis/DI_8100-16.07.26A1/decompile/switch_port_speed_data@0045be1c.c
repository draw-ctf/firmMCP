/* 
 * Function: switch_port_speed_data 
 * Address: 0x45be1c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void switch_port_speed_data(undefined4 param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  char acStack_210 [512];
  
  memset(acStack_210,0,0x200);
  uVar1 = jhl_nv_get_def("switch_port_rate");
  uVar2 = snprintf(acStack_210,0x200,"{rate:\'%s\'}",uVar1);
  uVar3 = 0x1ff;
  if (uVar2 < 0x200) {
    uVar3 = uVar2;
  }
  httpd_cgi_ret(param_1,acStack_210,uVar3,4);
  return;
}

