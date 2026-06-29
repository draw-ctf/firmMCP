/* 
 * Function: upnp_ctrl_file_exists 
 * Address: 0x424f18 
 * Callers: 0x425000(upnp_ctrl_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void upnp_ctrl_file_exists(int param_1)

{
  int iVar1;
  char local_210 [2];
  char local_20e;
  
  if ((*(int *)(param_1 + 0x192b0) < 5) && (iVar1 = f_exists("/var/spool/upnp.delete"), iVar1 == 1))
  {
    *(int *)(param_1 + 0x192b0) = *(int *)(param_1 + 0x192b0) + 1;
    iVar1 = jiffies_get();
    *(code **)(param_1 + 0x1929c) = upnp_ctrl_file_exists;
    *(int *)(param_1 + 0x19298) = iVar1 + 1000;
    *(int *)(param_1 + 0x192a0) = param_1;
    add_timer(param_1 + 0x19290);
    return;
  }
  local_210[0] = '{';
  local_210[1] = '}';
  local_20e = '\0';
  httpd_cgi_ret(param_1,local_210,2,4);
  return;
}

