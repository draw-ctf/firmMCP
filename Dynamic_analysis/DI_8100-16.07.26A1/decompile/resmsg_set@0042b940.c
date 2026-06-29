/* 
 * Function: resmsg_set 
 * Address: 0x42b940 
 * Callers: 0x42b95c(save_variables) 
 * Callees:  
 */

void resmsg_set(char *param_1)

{
  strcpy(msg_buf,param_1);
  return;
}

