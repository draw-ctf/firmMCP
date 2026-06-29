/* 
 * Function: mask_addr_to_inet 
 * Address: 0x46acc0 
 * Callers: 0x46b17c(ipsec_road_asp), 0x46c054(ipsec_net_asp) 
 * Callees:  
 */

int mask_addr_to_inet(char *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  in_addr local_10 [2];
  
  iVar3 = 0;
  inet_aton(param_1,local_10);
  uVar2 = 1;
  uVar1 = local_10[0].s_addr >> 0x18 & 1;
  while (uVar1 == 0) {
    uVar2 = uVar2 << 1;
    iVar3 = iVar3 + 1;
    uVar1 = (local_10[0].s_addr >> 0x18 | local_10[0].s_addr >> 8 & 0xff00 |
             (local_10[0].s_addr & 0xff00) << 8 | local_10[0].s_addr << 0x18) & uVar2;
  }
  return 0x20 - iVar3;
}

