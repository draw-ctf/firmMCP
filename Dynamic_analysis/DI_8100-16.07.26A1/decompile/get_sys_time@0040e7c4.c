/* 
 * Function: get_sys_time 
 * Address: 0x40e7c4 
 * Callers: 0x415564(jhl_user_login_add), 0x42c45c(FUN_0042c45c), 0x48305c(dlink_index_data) 
 * Callees:  
 */

time_t get_sys_time(void)

{
  time_t local_10 [2];
  
  time(local_10);
  return local_10[0];
}

