/* 
 * Function: saveparm_usb_asp 
 * Address: 0x440a60 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x43ebd0(arp_st_getfile) 
 */

void saveparm_usb_asp(undefined4 param_1)

{
  undefined4 *puVar1;
  char *pcVar2;
  int iVar3;
  size_t sVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  char *pcVar8;
  undefined4 uVar9;
  char local_150 [4];
  char local_14c [4];
  char local_148 [4];
  char local_144 [4];
  char local_140 [4];
  undefined2 auStack_13c [22];
  char cStack_110;
  char acStack_10f [63];
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  uint local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined1 local_b4;
  undefined *local_50;
  undefined *local_4c;
  char *local_48;
  undefined4 local_44;
  char *local_40;
  undefined *local_3c;
  char *local_38;
  char *local_34;
  undefined4 local_30;
  char *local_28;
  undefined *local_24;
  char *local_20;
  char *local_1c;
  undefined4 local_18;
  
  pcVar2 = (char *)httpd_get_parm(param_1,"id");
  iVar3 = check_usb_state();
  if (iVar3 == 0) {
    uVar9 = 0x1c;
    local_d0 = 0x7465727b;
    local_b4 = 0;
    local_cc = 0x6d2c313a;
    local_c8 = 0x273a6773;
    local_c4 = 0xc9425355;
    local_c0 = 0xceb8b1e8;
    local_bc = 0xbdacc1b4;
    local_b8 = 0x7d2721d3;
    goto LAB_00440afc;
  }
  create_dir("/tmp/mnt/sda1/parm/");
  iVar3 = strcmp(pcVar2,"all");
  if (iVar3 == 0) {
    local_44 = DAT_005d48cc;
    local_150[0] = '/';
    local_150[1] = 't';
    local_150[2] = 'm';
    local_150[3] = 'p';
    local_140[0] = 'X';
    local_140[1] = '\0';
    local_148[0] = 'k';
    local_148[1] = 'u';
    local_148[2] = 'p';
    local_148[3] = 'X';
    local_4c = PTR_s_backup_005d48c4;
    local_144[0] = 'X';
    local_144[1] = 'X';
    local_144[2] = 'X';
    local_144[3] = 'X';
    local_50 = PTR_s_nvram_005d48c0;
    local_48 = (char *)DAT_005d48c8;
    local_14c[0] = '/';
    local_14c[1] = 'b';
    local_14c[2] = 'a';
    local_14c[3] = 'c';
    mkstemp(local_150);
    local_48 = local_150;
    sprintf(&cStack_110,">%s.msg",local_150);
    _eval(&local_50,&cStack_110,0,0);
    iVar3 = f_exists(local_150);
    if (iVar3 == 0) {
      local_28 = "mv";
      local_24 = &DAT_00580be4;
      local_1c = "/tmp/mnt/sda1/parm/router_parm.cfg";
      local_18 = 0;
      local_20 = acStack_10f;
      _eval(&local_28,0,0,0);
      unlink(acStack_10f);
    }
    else {
      local_40 = "mv";
      local_3c = &DAT_00580be4;
      local_34 = "/tmp/mnt/sda1/parm/router_parm.cfg";
      local_30 = 0;
      local_38 = local_150;
      _eval(&local_40,0,0,0);
      unlink(acStack_10f);
    }
  }
  else {
    iVar3 = strcmp(pcVar2,"mr");
    if (iVar3 == 0) {
      pcVar2 = (char *)nvram_get("mrprot");
      if (pcVar2 == (char *)0x0) {
        pcVar2 = " ";
      }
      sVar4 = strlen(pcVar2);
      f_write("/tmp/mnt/sda1/parm/mr_parm.cfg",pcVar2,sVar4,0,0);
    }
    else {
      iVar3 = strcmp(pcVar2,"arp");
      if (iVar3 == 0) {
        iVar3 = mem_malloc(0x100000);
        if (iVar3 == 0) {
          puVar1 = &DAT_005844c0;
          pcVar2 = local_150;
          do {
            pcVar8 = pcVar2;
            puVar7 = puVar1;
            uVar9 = puVar7[1];
            uVar5 = puVar7[2];
            uVar6 = puVar7[3];
            *(undefined4 *)pcVar8 = *puVar7;
            *(undefined4 *)(pcVar8 + 4) = uVar9;
            *(undefined4 *)(pcVar8 + 8) = uVar5;
            *(undefined4 *)(pcVar8 + 0xc) = uVar6;
            pcVar2 = pcVar8 + 0x10;
            puVar1 = puVar7 + 4;
          } while (puVar7 + 4 != &DAT_005844e0);
          uVar9 = 0x25;
          *(undefined2 *)(pcVar8 + 0x14) = *(undefined2 *)(puVar7 + 5);
          pcVar2[0] = -0x4c;
          pcVar2[1] = -0x1a;
          pcVar2[2] = '!';
          pcVar2[3] = '\'';
LAB_00440afc:
          httpd_cgi_ret(param_1,&local_d0,uVar9,4);
          return;
        }
        uVar9 = arp_st_getfile(iVar3,0x100000);
        pcVar2 = "/tmp/mnt/sda1/parm/arp_parm.cfg";
      }
      else {
        iVar3 = strcmp(pcVar2,"user");
        if (iVar3 != 0) goto LAB_00440bb4;
        iVar3 = mem_malloc(0x100000);
        if (iVar3 == 0) {
          puVar1 = &DAT_005844c0;
          pcVar2 = local_150;
          do {
            pcVar8 = pcVar2;
            puVar7 = puVar1;
            uVar9 = puVar7[1];
            uVar5 = puVar7[2];
            uVar6 = puVar7[3];
            *(undefined4 *)pcVar8 = *puVar7;
            *(undefined4 *)(pcVar8 + 4) = uVar9;
            *(undefined4 *)(pcVar8 + 8) = uVar5;
            *(undefined4 *)(pcVar8 + 0xc) = uVar6;
            pcVar2 = pcVar8 + 0x10;
            puVar1 = puVar7 + 4;
          } while (puVar7 + 4 != &DAT_005844e0);
          uVar9 = 0x25;
          *(undefined2 *)(pcVar8 + 0x14) = *(undefined2 *)(puVar7 + 5);
          pcVar2[0] = -0x4c;
          pcVar2[1] = -0x1a;
          pcVar2[2] = '!';
          pcVar2[3] = '\'';
          goto LAB_00440afc;
        }
        uVar9 = user_get_file(iVar3,0x100000,0);
        pcVar2 = "/tmp/mnt/sda1/parm/user_parm.cfg";
      }
      f_write(pcVar2,iVar3,uVar9,0,0);
      mem_free(iVar3);
    }
  }
LAB_00440bb4:
  sync();
  local_d0 = 0x7465727b;
  local_cc = 0x6d2c303a;
  local_c4 = 0x7d276b6f;
  local_c8 = 0x273a6773;
  local_c0 = local_c0 & 0xffffff00;
  httpd_cgi_ret(param_1,&local_d0,0x10,4);
  return;
}

