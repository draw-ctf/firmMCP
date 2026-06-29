/* 
 * Function: webauth_data_timeout 
 * Address: 0x44df98 
 * Callers: 0x44e108(webauth_data) 
 * Callees: 0x44dcd4(webauth_data_send) 
 */

void webauth_data_timeout(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_418;
  undefined4 local_414;
  undefined4 local_40c;
  undefined4 local_408;
  int local_404;
  
  memset(&local_418,0,0x400);
  local_418 = 0x10;
  local_40c = 0x29;
  local_414 = 0x18;
  local_408 = *(undefined4 *)(param_1 + 0x1924c);
  iVar1 = jianhl_order_opt_fun(&local_418,0x18);
  iVar2 = local_404;
  if (iVar1 != 0) {
    iVar2 = 0;
  }
  local_404 = iVar2;
  if ((iVar2 == 0) && (*(int *)(param_1 + 0x192b0) < 5)) {
    *(int *)(param_1 + 0x192b0) = *(int *)(param_1 + 0x192b0) + 1;
    iVar2 = jiffies_get();
    *(int *)(param_1 + 0x192a0) = param_1;
    *(code **)(param_1 + 0x1929c) = webauth_data_timeout;
    *(int *)(param_1 + 0x19298) = iVar2 + 1000;
    add_timer(param_1 + 0x19290);
    return;
  }
  *(code **)(param_1 + 0x1929c) = httpd_keep_alive_timeout;
  iVar1 = jiffies_get();
  *(int *)(param_1 + 0x19298) = iVar1 + 5000;
  add_timer(param_1 + 0x19290);
  webauth_data_send(param_1,iVar2);
  return;
}

