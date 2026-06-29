/* 
 * Function: arp_st_del 
 * Address: 0x43e838 
 * Callers: 0x43f658(arp_st_asp), 0x4402f0(arp_list_st_asp) 
 * Callees:  
 */

undefined4 arp_st_del(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_88 [104];
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  undefined1 *local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar1 = get_devname(param_1,auStack_88,param_2);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    local_20 = &DAT_00487798;
    local_1c = &DAT_00583efc;
    local_18 = &DAT_0057fda8;
    local_14 = auStack_88;
    local_c = 0;
    local_10 = param_2;
    _eval(&local_20,0,0,0);
    uVar2 = 0;
  }
  return uVar2;
}

