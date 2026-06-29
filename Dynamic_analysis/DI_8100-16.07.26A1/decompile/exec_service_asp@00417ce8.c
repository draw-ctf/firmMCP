/* 
 * Function: exec_service_asp 
 * Address: 0x417ce8 
 * Callers: 0x41fe9c(base_exec_service_asp), 0x42032c(FUN_0042032c), 0x421170(router_asp), 0x42145c(nat_base_asp), 0x425620(ovpn_asp) 
 * Callees: 0x4179dc(exec_service_timeout) 
 */

undefined4 exec_service_asp(int param_1)

{
  *(undefined4 *)(param_1 + 0x192b0) = 0;
  *(undefined4 *)(param_1 + 0x192b4) = 0;
  exec_service_timeout();
  return 0;
}

