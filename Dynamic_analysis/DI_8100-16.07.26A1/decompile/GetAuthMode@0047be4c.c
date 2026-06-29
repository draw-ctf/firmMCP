/* 
 * Function: GetAuthMode 
 * Address: 0x47be4c 
 * Callers: 0x47bf30(get_auth_mode) 
 * Callees:  
 */

char * GetAuthMode(char param_1)

{
  if (param_1 == '\0') {
    return "OPEN";
  }
  if (param_1 == '\x01') {
    return "SHARED";
  }
  if (param_1 == '\x02') {
    return "AUTOWEP";
  }
  if (param_1 == '\x03') {
    return "WPA";
  }
  if (param_1 == '\x04') {
    return "WPAPSK";
  }
  if (param_1 == '\x05') {
    return "WPANONE";
  }
  if (param_1 == '\x06') {
    return "WPA2";
  }
  if (param_1 != '\a') {
    if (param_1 == '\b') {
      return "WPA1WPA2";
    }
    if (param_1 != '\t') {
      return "UNKNOW";
    }
    return "WPA1PSKWPA2PSK";
  }
  return "WPA2PSK";
}

