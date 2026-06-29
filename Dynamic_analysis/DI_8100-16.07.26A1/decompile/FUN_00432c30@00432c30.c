/* 
 * Function: FUN_00432c30 
 * Address: 0x432c30 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void FUN_00432c30(undefined4 param_1)

{
  char cVar1;
  undefined *puVar2;
  char cVar3;
  int iVar4;
  char *__s;
  undefined4 uVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  undefined4 uVar9;
  char *pcVar10;
  int iVar11;
  int iVar12;
  undefined1 auStack_668 [8];
  int local_660;
  int local_65c;
  char local_628 [12];
  char local_61c [8];
  char local_614 [2];
  char local_612;
  char local_608;
  undefined4 local_5f0;
  undefined4 local_5ec;
  char acStack_228 [512];
  
  iVar4 = sq_file_get_max_wan();
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    local_628[0] = '{';
    local_628[1] = 'e';
    local_628[2] = 'r';
    local_628[3] = 'r';
    local_628[4] = ':';
    local_628[5] = '\'';
    local_628[6] = 'm';
    local_628[7] = 'e';
    local_61c[0] = 'l';
    local_61c[1] = 'l';
    local_61c[2] = 'o';
    local_61c[3] = 'c';
    local_612 = '\0';
    local_628[8] = 'm';
    local_628[9] = '_';
    local_628[10] = 'm';
    local_628[0xb] = 'a';
    local_61c[4] = ' ';
    local_61c[5] = 'e';
    local_61c[6] = 'r';
    local_61c[7] = 'r';
    local_614[0] = '\'';
    local_614[1] = '}';
    __s = local_628;
    iVar12 = 0x16;
    uVar5 = 4;
  }
  else {
    iVar12 = 8;
    iVar11 = 0;
    builtin_strncpy(__s,"{wans:[ ",9);
    if (0 < iVar4) {
      do {
        uVar5 = jhl_nvget("wan_ifname",iVar11);
        pcVar6 = (char *)nvram_get(uVar5);
        if (pcVar6 == (char *)0x0) {
          pcVar6 = "";
        }
        if (*pcVar6 == '\0') break;
        uVar5 = jhl_nvget("qos_dk",iVar11);
        pcVar7 = (char *)nvram_get(uVar5);
        if ((pcVar7 == (char *)0x0) || (*pcVar7 == '\0')) {
LAB_00432dd4:
          iVar8 = sprintf(__s + iVar12,"{wanid:%d,set_speed_up:0,set_speed_down:0,",iVar11);
        }
        else {
          strncpy(acStack_228,pcVar7,0x200);
          iVar8 = split_string(acStack_228,0x7c,auStack_668,0xe);
          if ((iVar8 < 3) || ((local_660 == 0 || (local_65c == 0)))) goto LAB_00432dd4;
          iVar8 = sprintf(__s + iVar12,"{wanid:%d,set_speed_up:%s,set_speed_down:%s,",iVar11,
                          local_660,local_65c);
        }
        iVar12 = iVar12 + iVar8;
        uVar5 = jhl_nvget("wan_down",iVar11);
        pcVar7 = (char *)nvram_get(uVar5);
        if ((pcVar7 == (char *)0x0) ||
           (iVar8 = strcmp(pcVar7,"1"), puVar2 = PTR_s___005cfac8, iVar8 != 0)) {
          iVar8 = jhl_iface_link_up_check(pcVar6,iVar11);
          puVar2 = PTR_s___005cfac8;
          if (iVar8 != 0) {
            pcVar7 = __s + iVar12;
            pcVar6 = "now_speed_up:0,now_speed_down:0},";
            do {
              pcVar10 = pcVar6;
              uVar5 = *(undefined4 *)(pcVar10 + 4);
              uVar9 = *(undefined4 *)(pcVar10 + 8);
              *(undefined4 *)pcVar7 = *(undefined4 *)pcVar10;
              *(undefined4 *)(pcVar7 + 4) = uVar5;
              uVar5 = *(undefined4 *)(pcVar10 + 0xc);
              *(undefined4 *)(pcVar7 + 8) = uVar9;
              pcVar6 = pcVar10 + 0x10;
              *(undefined4 *)(pcVar7 + 0xc) = uVar5;
              pcVar7 = pcVar7 + 0x10;
            } while (pcVar6 != puVar2);
            cVar3 = pcVar10[0x11];
            goto LAB_00432d38;
          }
          memset(local_628,0,0x400);
          local_628[0] = '\x0e';
          local_628[1] = '\0';
          local_628[2] = '\0';
          local_628[3] = '\0';
          local_608 = (char)iVar11 + '\x01';
          local_61c[0] = '\x04';
          local_61c[1] = '\0';
          local_61c[2] = '\0';
          local_61c[3] = '\0';
          local_628[4] = -0x50;
          local_628[5] = '\0';
          local_628[6] = '\0';
          local_628[7] = '\0';
          iVar8 = jianhl_order_opt_fun(local_628,0xb0);
          if (iVar8 != 0) {
            memset(__s,0,0x100000);
            iVar12 = 0x15;
            builtin_strncpy(__s,"{err:\'get_opt false\'}",0x16);
            goto LAB_00432f38;
          }
          iVar8 = sprintf(__s + iVar12,"now_speed_up:%lu,now_speed_down:%lu},",local_5f0,local_5ec);
          iVar12 = iVar12 + iVar8;
        }
        else {
          pcVar7 = __s + iVar12;
          pcVar6 = "now_speed_up:0,now_speed_down:0},";
          do {
            pcVar10 = pcVar6;
            uVar5 = *(undefined4 *)(pcVar10 + 4);
            uVar9 = *(undefined4 *)(pcVar10 + 8);
            *(undefined4 *)pcVar7 = *(undefined4 *)pcVar10;
            *(undefined4 *)(pcVar7 + 4) = uVar5;
            uVar5 = *(undefined4 *)(pcVar10 + 0xc);
            *(undefined4 *)(pcVar7 + 8) = uVar9;
            pcVar6 = pcVar10 + 0x10;
            *(undefined4 *)(pcVar7 + 0xc) = uVar5;
            pcVar7 = pcVar7 + 0x10;
          } while (pcVar6 != puVar2);
          cVar3 = pcVar10[0x11];
LAB_00432d38:
          cVar1 = *pcVar6;
          iVar12 = iVar12 + 0x21;
          pcVar7[1] = cVar3;
          *pcVar7 = cVar1;
        }
        iVar11 = iVar11 + 1;
      } while (iVar11 < iVar4);
    }
    pcVar6 = __s + iVar12 + -1;
    *pcVar6 = ']';
    pcVar6[2] = '\0';
    pcVar6[1] = '}';
    iVar12 = iVar12 + 1;
LAB_00432f38:
    uVar5 = 8;
  }
  httpd_cgi_ret(param_1,__s,iVar12,uVar5);
  return;
}

