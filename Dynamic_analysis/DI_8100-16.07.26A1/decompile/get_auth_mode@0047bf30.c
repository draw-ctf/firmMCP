/* 
 * Function: get_auth_mode 
 * Address: 0x47bf30 
 * Callers: 0x47c1c4(get_site_survey_data), 0x47cee8(get_site_survey_info) 
 * Callees: 0x47bb9c(GetEncryptType), 0x47be4c(GetAuthMode) 
 */

undefined ** get_auth_mode(undefined1 param_1,char param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (param_2 == '\x01') {
    DAT_005d9ac4 = 0;
    DAT_005d9ac0 = (undefined *)0x454e4f4e;
    return &DAT_005d9ac0;
  }
  if (param_2 == '\0') {
    DAT_005d9ac0 = &DAT_00504557;
    return &DAT_005d9ac0;
  }
  uVar1 = GetAuthMode(param_1);
  uVar2 = GetEncryptType(param_2);
  sprintf((char *)&DAT_005d9ac0,"%s/%s",uVar1,uVar2);
  return &DAT_005d9ac0;
}

