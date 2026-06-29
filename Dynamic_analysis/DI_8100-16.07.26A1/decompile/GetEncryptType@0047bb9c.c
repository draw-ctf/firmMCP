/* 
 * Function: GetEncryptType 
 * Address: 0x47bb9c 
 * Callers: 0x47bc20(getWlanWdsInfo), 0x47bf30(get_auth_mode) 
 * Callees:  
 */

char * GetEncryptType(char param_1)

{
  if (param_1 == '\x01') {
    return (char *)&DAT_0058a3bc;
  }
  if (param_1 == '\0') {
    return (char *)&PTR_DAT_0058a598;
  }
  if (param_1 == '\x04') {
    return &DAT_0058a504;
  }
  if (param_1 != '\x06') {
    if (param_1 != '\b') {
      return "UNKNOW";
    }
    return &DAT_0058a514;
  }
  return (char *)&PTR_DAT_0058a518;
}

