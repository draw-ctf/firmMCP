/* 
 * Function: show_ipsec_status 
 * Address: 0x46c934 
 * Callers: 0x46cf88(ipsec_state_data) 
 * Callees: 0x46c8dc(FUN_0046c8dc) 
 */

undefined4 show_ipsec_status(void)

{
  uint uVar1;
  uint *puVar2;
  char *pcVar3;
  int iVar4;
  ssize_t sVar5;
  int __fd;
  size_t sVar6;
  hostent *phVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  int iVar14;
  undefined4 *puVar15;
  int iVar16;
  int iVar17;
  undefined1 *__dest;
  char local_2b48 [4];
  undefined4 local_2b44 [127];
  undefined4 local_2948 [36];
  undefined1 auStack_28b8 [10240];
  char *local_b8 [5];
  char *local_a4;
  char acStack_50 [32];
  int local_30;
  undefined4 local_2c;
  
  local_30 = 0;
  pcVar3 = (char *)nvram_get("ipsec_mode");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
  }
  memset(&ipsec_info,0,0x820);
  local_2c = 1;
  iVar4 = strcmp(pcVar3,"net");
  if (iVar4 == 0) {
    memset(auStack_28b8,0,0x2800);
    iVar16 = 0;
    jhl_parm_get("ipsec_net_users",auStack_28b8,0x2800);
    jhl_system("racoonctl -s /var/run/racoon.sock show-sa esp >/etc/racoon/ipsec.status");
    iVar4 = split_string(auStack_28b8,0x3c,local_2948,0x24);
    if (0 < iVar4) {
      __dest = &ipsec_info;
      puVar15 = local_2948;
      iVar14 = 0;
      do {
        iVar17 = split_string(*puVar15,0x7c,local_b8,0x1a);
        pcVar3 = local_a4;
        if (0x19 < iVar17) {
          sVar6 = strlen(local_a4);
          memcpy(&DAT_005f8144 + iVar14,pcVar3,sVar6);
          iVar17 = is_domain(local_a4);
          if (iVar17 != 0) {
            phVar7 = gethostbyname(local_a4);
            if ((((phVar7 == (hostent *)0x0) || (*phVar7->h_addr_list == (char *)0x0)) ||
                ((iVar17 = phVar7->h_addrtype, iVar17 != 2 && (iVar17 != 10)))) ||
               (pcVar3 = inet_ntop(iVar17,*phVar7->h_addr_list,acStack_50,0x20),
               pcVar3 == (char *)0x0)) goto LAB_0046cd68;
            local_a4 = acStack_50;
          }
          memset(local_2b48,0,0x200);
          sprintf(local_2b48,"cat /etc/racoon/ipsec.status |grep %s |wc -l >/etc/racoon/tmp123",
                  local_a4);
          jhl_system(local_2b48);
          pcVar3 = local_b8[0];
          sVar6 = strlen(local_b8[0]);
          memcpy(__dest,pcVar3,sVar6);
          iVar17 = open("/etc/racoon/tmp123",0);
          if (-1 < iVar17) {
            memset(local_2b48,0,0x200);
            sVar5 = read(iVar17,local_2b48,0x20);
            close(iVar17);
            if ((0 < sVar5) && (iVar17 = FUN_0046c8dc(local_2b48,sVar5), 1 < iVar17)) {
              __dest[0x40] = 1;
            }
          }
          iVar14 = iVar14 + 0x41;
          __dest = __dest + 0x41;
          local_30 = local_30 + 1;
          local_2c = 0;
          if (local_30 == 0x20) {
            return 0;
          }
        }
LAB_0046cd68:
        iVar16 = iVar16 + 1;
        puVar15 = puVar15 + 1;
      } while (iVar16 < iVar4);
    }
  }
  else {
    iVar4 = strcmp(pcVar3,"road");
    if (iVar4 != 0) {
      return 1;
    }
    memset(local_2b48,0,0x200);
    pcVar3 = "racoonctl -s /var/run/racoon.sock show-sa isakmp |wc -l >/etc/racoon/tmp123";
    pcVar13 = local_2b48;
    do {
      pcVar12 = pcVar13;
      pcVar11 = pcVar3;
      uVar8 = *(undefined4 *)(pcVar11 + 4);
      uVar9 = *(undefined4 *)(pcVar11 + 8);
      uVar10 = *(undefined4 *)(pcVar11 + 0xc);
      *(undefined4 *)pcVar12 = *(undefined4 *)pcVar11;
      *(undefined4 *)(pcVar12 + 4) = uVar8;
      *(undefined4 *)(pcVar12 + 8) = uVar9;
      *(undefined4 *)(pcVar12 + 0xc) = uVar10;
      pcVar13 = pcVar12 + 0x10;
      pcVar3 = pcVar11 + 0x10;
    } while (pcVar11 + 0x10 != "coon/tmp123");
    uVar8 = *(undefined4 *)(pcVar11 + 0x18);
    *(undefined4 *)(pcVar12 + 0x14) = *(undefined4 *)(pcVar11 + 0x14);
    *(undefined4 *)(pcVar12 + 0x18) = uVar8;
    pcVar13[0] = 'c';
    pcVar13[1] = 'o';
    pcVar13[2] = 'o';
    pcVar13[3] = 'n';
    jhl_system(local_2b48);
    iVar4 = open("/etc/racoon/tmp123",0);
    if (-1 < iVar4) {
      memset(local_2b48,0,0x200);
      sVar5 = read(iVar4,local_2b48,0x20);
      close(iVar4);
      if ((0 < sVar5) && (iVar4 = FUN_0046c8dc(local_2b48,sVar5), 1 < iVar4)) {
        iVar14 = 2;
        iVar16 = 0;
        do {
          memset(local_2b48,0,0x200);
          sprintf(local_2b48,
                  "racoonctl -s /var/run/racoon.sock show-sa isakmp |sed -n \'%dp\' |sed \'s/\\(.*\\)\\.\\(.*\\)\\.\\(.*\\)\\.\\(.*\\)\\.\\(.*\\) .*/\\1.\\2.\\3.\\4/\' >/etc/racoon/tmp123"
                  ,iVar14);
          jhl_system(local_2b48);
          __fd = open("/etc/racoon/tmp123",0);
          iVar17 = iVar16;
          if (-1 < __fd) {
            memset(local_2b48,0,0x200);
            sVar6 = read(__fd,local_2b48,0x20);
            close(__fd);
            if (1 < (int)sVar6) {
              pcVar3 = strchr(local_2b48,0xd);
              if (pcVar3 == (char *)0x0) {
                pcVar3 = strchr(local_2b48,10);
                if (pcVar3 != (char *)0x0) {
                  sVar6 = (int)pcVar3 - (int)local_2b48;
                }
              }
              else {
                sVar6 = (int)pcVar3 - (int)local_2b48;
              }
              memcpy(&DAT_005f8144 + iVar16,local_2b48,sVar6);
              builtin_strncpy(&ipsec_info + iVar16,"Road",4);
              builtin_strncpy((char *)((int)&DAT_005f8128 + iVar16)," War",4);
              uVar1 = iVar16 + 0x5f812fU & 3;
              puVar2 = (uint *)((iVar16 + 0x5f812fU) - uVar1);
              *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)0x726f6972 >> (3 - uVar1) * 8;
              iVar17 = iVar16 + 0x41;
              local_30 = local_30 + 1;
              uVar1 = (int)&DAT_005f812c + iVar16 & 3;
              puVar2 = (uint *)(((int)&DAT_005f812c + iVar16) - uVar1);
              *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | 0x726f6972U << uVar1 * 8;
              (&DAT_005f8164)[iVar16] = 1;
              local_2c = 0;
              if (local_30 == 0x20) {
                return 0;
              }
            }
          }
          iVar14 = iVar14 + 1;
          iVar16 = iVar17;
        } while (iVar14 <= iVar4);
      }
    }
  }
  return local_2c;
}

