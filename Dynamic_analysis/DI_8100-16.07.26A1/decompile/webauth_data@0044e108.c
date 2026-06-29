/* 
 * Function: webauth_data 
 * Address: 0x44e108 
 * Callers: 0x44e740(auth_asp) 
 * Callees: 0x44df98(webauth_data_timeout) 
 */

undefined4 webauth_data(int param_1)

{
  *(undefined4 *)(param_1 + 0x192b0) = 0;
  webauth_data_timeout();
  return 0;
}

