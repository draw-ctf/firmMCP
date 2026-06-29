/* 
 * Function: arp_st_get 
 * Address: 0x43e9fc 
 * Callers: 0x43efb0(arpstsfile_cgi), 0x43f658(arp_st_asp), 0x4402f0(arp_list_st_asp), 0x440f58(restore_usb_cgi) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

int arp_st_get(char *param_1,size_t param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  char *__s;
  uint uVar4;
  undefined4 uVar5;
  uint *puVar6;
  int iVar7;
  
  puVar1 = (undefined4 *)mem_malloc(0x100000);
  iVar7 = 0;
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 3;
    puVar1[3] = 7;
    puVar1[1] = 0x100000;
    iVar2 = jianhl_order_opt_fun(puVar1,0x100000);
    puVar6 = puVar1 + 6;
    if (iVar2 == 0) {
      memset(param_1,0,param_2);
      iVar2 = 0;
      if (0 < (int)puVar1[5]) {
        __s = param_1;
        do {
          iVar2 = iVar2 + 1;
          uVar5 = 1;
          if ((puVar6[6] != 2) && (uVar5 = 2, puVar6[6] != 4)) {
            uVar5 = 0;
          }
          uVar4 = *puVar6;
          iVar3 = sprintf(__s,"%s|%u|%02x:%02x:%02x:%02x:%02x:%02x|%d|%s<",puVar6 + 0xd,
                          uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 |
                          uVar4 << 0x18,(uint)(byte)puVar6[3],(uint)*(byte *)((int)puVar6 + 0xd),
                          (uint)*(byte *)((int)puVar6 + 0xe),(uint)*(byte *)((int)puVar6 + 0xf),
                          (uint)(byte)puVar6[4],(uint)*(byte *)((int)puVar6 + 0x11),uVar5,puVar6 + 7
                         );
          iVar7 = iVar7 + iVar3;
          puVar6 = puVar6 + 0x18;
          __s = param_1 + iVar7;
        } while ((iVar7 <= (int)(param_2 - 0x32)) && (iVar2 < (int)puVar1[5]));
      }
    }
    mem_free(puVar1);
  }
  return iVar7;
}

