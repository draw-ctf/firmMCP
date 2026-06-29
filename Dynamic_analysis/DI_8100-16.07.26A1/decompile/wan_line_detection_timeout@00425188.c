/* 
 * Function: wan_line_detection_timeout 
 * Address: 0x425188 
 * Callers: 0x4253f0(wan_line_detection_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void wan_line_detection_timeout(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  char acStack_320 [512];
  char acStack_120 [128];
  char acStack_a0 [128];
  
  uVar1 = httpd_get_parm(param_1,"iface");
  pcVar3 = "static";
  uVar1 = J_atoi(uVar1);
  sprintf(acStack_120,"/tmp/wan_detection_pppoe_%d",uVar1);
  sprintf(acStack_a0,"/tmp/wan_detection_dhcp_%d",uVar1);
  if (*(int *)(param_1 + 0x192b0) < 5) {
    memset(acStack_320,0,0x200);
    f_read(acStack_120,acStack_320,0x20);
    pcVar3 = "pppoe";
    iVar2 = strcmp(acStack_320,"pppoe");
    if (iVar2 != 0) {
      memset(acStack_320,0,0x200);
      f_read(acStack_a0,acStack_320,0x20);
      pcVar3 = "dhcp";
      iVar2 = strcmp(acStack_320,"dhcp");
      if (iVar2 != 0) {
        *(int *)(param_1 + 0x192b0) = *(int *)(param_1 + 0x192b0) + 1;
        iVar2 = jiffies_get();
        *(int *)(param_1 + 0x192a0) = param_1;
        *(code **)(param_1 + 0x1929c) = wan_line_detection_timeout;
        *(int *)(param_1 + 0x19298) = iVar2 + 2000;
        add_timer(param_1 + 0x19290);
        return;
      }
    }
  }
  *(code **)(param_1 + 0x1929c) = httpd_keep_alive_timeout;
  iVar2 = jiffies_get();
  *(int *)(param_1 + 0x19298) = iVar2 + 5000;
  add_timer(param_1 + 0x19290);
  iVar2 = sprintf(acStack_320,"{proto:\'%s\'}",pcVar3);
  httpd_cgi_ret(param_1,acStack_320,iVar2,4);
  return;
}

