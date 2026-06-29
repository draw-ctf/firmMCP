/* 
 * Function: jhl_nat_more_add_wanip 
 * Address: 0x423af0 
 * Callers: 0x4241a4(menu_nat_more_asp) 
 * Callees:  
 */

void jhl_nat_more_add_wanip(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  char *pcVar2;
  char *pcVar3;
  char *__s1;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined1 auStack_268 [256];
  uint local_168;
  uint local_164;
  undefined1 auStack_68 [32];
  undefined *local_48;
  char *local_44;
  undefined *local_40;
  undefined1 *local_3c;
  undefined *local_38;
  char *local_34;
  undefined4 local_30;
  
  memset(auStack_268,0,0x100);
  uVar1 = jhl_nvget("wan_ifname",param_1);
  pcVar2 = (char *)nvram_get(uVar1);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  uVar1 = jhl_nvget("wan_name",param_1);
  pcVar3 = (char *)nvram_get(uVar1);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
  }
  if (((*pcVar3 != '\0') && (pcVar2 != (char *)0x0)) && (*pcVar2 != '\0')) {
    uVar1 = jhl_nvget("wan_down",param_1);
    __s1 = (char *)nvram_get(uVar1);
    if ((((__s1 == (char *)0x0) || (iVar4 = strcmp(__s1,"1"), iVar4 != 0)) &&
        ((iVar4 = jhl_iface_link_up_check(pcVar2,param_1), iVar4 == 0 &&
         ((iVar4 = jhl_get_wan_proto(param_1), iVar4 != 0 && (iVar4 != 8)))))) &&
       (iVar4 = jhl_check_wanup(param_1), iVar4 != 0)) {
      memset(&local_168,0,0x100);
      iVar4 = get_iplist_str(&local_168,param_2);
      if (iVar4 != 0) {
        uVar5 = local_168 >> 0x18 | (local_168 & 0xff0000) >> 8 | (local_168 & 0xff00) << 8 |
                local_168 << 0x18;
        uVar6 = local_164 >> 0x18 | (local_164 & 0xff0000) >> 8 | (local_164 & 0xff00) << 8 |
                local_164 << 0x18;
        if (uVar5 <= uVar6) {
          do {
            memset(auStack_268,0,0x100);
            IpToStr(auStack_68,
                    uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 | uVar5 << 0x18)
            ;
            iVar4 = get_duolan_ip(0,0,auStack_68,0);
            uVar5 = uVar5 + 1;
            if (iVar4 == 0) {
              uVar1 = jhl_nvget("wan_netmask",param_1);
              uVar1 = jhl_nv_get_def(uVar1);
              ip_get_duolan(auStack_68,uVar1,auStack_268);
              local_30 = 0;
              local_48 = &DAT_00582880;
              local_44 = "addr";
              local_40 = &DAT_0057fdc4;
              local_38 = &DAT_00580534;
              local_3c = auStack_268;
              local_34 = pcVar3;
              _eval(&local_48,0,0,0);
            }
          } while (uVar5 <= uVar6);
        }
      }
    }
  }
  return;
}

