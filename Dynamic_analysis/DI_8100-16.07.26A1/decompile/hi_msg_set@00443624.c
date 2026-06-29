/* 
 * Function: hi_msg_set 
 * Address: 0x443624 
 * Callers: 0x4436b0(hi_set_msg_asp), 0x443920(msg_asp) 
 * Callees: 0x4434d0(__hi_msg_add), 0x4435a4(__hi_msg_del) 
 */

void hi_msg_set(undefined4 param_1,int param_2)

{
  if (param_2 != 0) {
    __hi_msg_add();
                    /* WARNING: Could not recover jumptable at 0x0044367c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    hi_msg_state_set(param_1,2,0);
    return;
  }
  __hi_msg_del();
                    /* WARNING: Could not recover jumptable at 0x004436a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  hi_msg_state_set(param_1,2,1);
  return;
}

