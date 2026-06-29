/* 
 * Function: arp_st_addall 
 * Address: 0x43e8dc 
 * Callers: 0x4402f0(arp_list_st_asp) 
 * Callees:  
 */

undefined4 arp_st_addall(undefined4 param_1,char *param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined *local_28;
  undefined *local_24;
  char *local_20;
  undefined4 local_1c;
  undefined *local_18;
  undefined4 local_14;
  
  puVar2 = &DAT_00584384;
  iVar1 = strcmp(param_2,"1");
  if (iVar1 == 0) {
    puVar2 = &DAT_00588124;
  }
  local_28 = &DAT_00487798;
  local_24 = &DAT_00583efc;
  local_20 = "addall";
  local_14 = 0;
  local_1c = param_1;
  local_18 = puVar2;
  _eval(&local_28,0,0,0);
  return 0;
}

