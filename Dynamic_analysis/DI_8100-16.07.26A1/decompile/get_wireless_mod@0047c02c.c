/* 
 * Function: get_wireless_mod 
 * Address: 0x47c02c 
 * Callers: 0x47c1c4(get_site_survey_data), 0x47cee8(get_site_survey_info) 
 * Callees:  
 */

char * get_wireless_mod(byte param_1)

{
  if (param_1 < 2) {
    return "11b";
  }
  if (param_1 == 2) {
    return "11a";
  }
  if (param_1 == 5) {
    return "11a/n";
  }
  if (param_1 != 3) {
    if (param_1 != 6) {
      return "unknow";
    }
    return "11b/g/n";
  }
  return "11b/g";
}

