/* 
 * Function: upfile_cgi 
 * Address: 0x42da50 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x42b73c(jhl_gl_reboot_timer), 0x42bfd0(prepare_upgrade), 0x42c770(find_file_head), 0x42c7c8(find_file_end), 0x42cb44(flash_Kernel_read), 0x42cd44(flash_Kernel_write), 0x42d15c(flash_Uboot_read), 0x42d35c(flash_Uboot_write), 0x46a858(user_opt_log_add) 
 */

void upfile_cgi(int param_1)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  void *__s1;
  uint uVar4;
  uint uVar5;
  char *__format;
  uint uVar6;
  undefined4 uVar7;
  uint *puVar8;
  int iVar9;
  size_t sVar10;
  int iVar11;
  char *pcVar12;
  uint uVar13;
  size_t sVar14;
  int iVar15;
  code *pcVar16;
  undefined4 local_1650;
  undefined4 local_164c;
  undefined4 local_1648;
  undefined4 local_1644;
  undefined2 local_1640;
  undefined1 local_163e;
  uint local_1250 [256];
  uint local_e50 [2];
  undefined4 local_e48;
  undefined4 local_e44;
  char local_e40 [4];
  char local_e3c [4];
  char local_e38;
  char acStack_a40 [2048];
  char acStack_240 [516];
  char *local_3c;
  int local_38;
  int local_34;
  int local_30;
  
  local_e48 = 0;
  local_e44 = 0;
  pcVar12 = &UNK_005822bc;
  local_34 = httpd_get_parm(param_1,"filename");
  local_38 = 0;
  local_30 = httpd_get_parm(param_1,"type");
  iVar9 = *(int *)(param_1 + 0x192a8);
  iVar11 = *(int *)(param_1 + 0x19220);
  pcVar1 = (char *)find_file_head(param_1,iVar9,iVar11);
  if (pcVar1 == (char *)0x0) {
    printf("%d\n",0xb92);
LAB_0042dbc4:
    pcVar1 = acStack_240;
    memset(pcVar1,0,0x200);
    __format = 
    "<html><head><script type=\'text/javascript\'>function init(){alert(\'%s\');window.parent.top.unblockUI();history.go(-1);}</script></head><body onLoad=\'init();\'></body></html>"
    ;
  }
  else {
    iVar9 = find_file_end(param_1,pcVar1,iVar11 - ((int)pcVar1 - iVar9));
    if (iVar9 == 0) {
      printf("%d\n",0xb99);
      goto LAB_0042dbc4;
    }
    iVar9 = iVar9 - (int)pcVar1;
    if ((((*pcVar1 == 'V') && (pcVar1[1] == 'E')) && (pcVar1[2] == 'R')) && (pcVar1[3] == '2')) {
      uVar5 = *(uint *)(pcVar1 + 0x3c);
      uVar13 = *(uint *)(pcVar1 + 0x30);
      uVar4 = *(uint *)(pcVar1 + 0x38);
      iVar11 = *(int *)(pcVar1 + 0x28);
      local_3c = pcVar1 + 0x4c;
      sVar14 = uVar13 >> 0x18 | (uVar13 & 0xff0000) >> 8 | (uVar13 & 0xff00) << 8 | uVar13 << 0x18;
      uVar13 = uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 | uVar4 << 0x18;
      uVar5 = uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 | uVar5 << 0x18;
      iVar15 = 0x4c;
      pcVar1 = pcVar1 + 0x24;
    }
    else {
      uVar5 = *(uint *)(pcVar1 + 0x18);
      sVar14 = *(size_t *)(pcVar1 + 0xc);
      uVar13 = *(uint *)(pcVar1 + 0x14);
      iVar11 = *(int *)(pcVar1 + 4);
      local_3c = pcVar1 + 0x28;
      uVar5 = uVar5 >> 0x18 | uVar5 >> 8 & 0xff00 | (uVar5 & 0xff00) << 8 | uVar5 << 0x18;
      iVar15 = 0x28;
    }
    if (((*pcVar1 != 'u') || (pcVar1[1] != 'b')) || ((pcVar1[2] != 'o' || (pcVar1[3] != 't')))) {
      get_upfile_version_flag(&local_e48);
      if (*pcVar1 == (char)local_e48) {
        if (((pcVar1[1] == local_e48._1_1_) && (pcVar1[2] == local_e48._2_1_)) &&
           (pcVar1[3] == local_e48._3_1_)) {
          iVar2 = jhl_hardversion_get();
          if (iVar2 == iVar11) {
            if (0xfffff < iVar9) goto LAB_0042dc80;
            pcVar12 = &UNK_005823a0;
          }
          else {
            pcVar12 = &UNK_00582390;
          }
          goto LAB_0042dbc4;
        }
      }
      pcVar12 = &DAT_005822cc;
      goto LAB_0042dbc4;
    }
    local_38 = 0x7b;
LAB_0042dc80:
    if (sVar14 + uVar13 + iVar15 != iVar9) {
      pcVar12 = &UNK_00582384;
      goto LAB_0042dbc4;
    }
    memset(local_1250,0,0x404);
    uVar13 = 0xff;
    puVar8 = local_e50;
    do {
      iVar9 = 8;
      uVar4 = uVar13;
      do {
        uVar3 = uVar4 & 1;
        uVar6 = uVar4 >> 1;
        uVar4 = uVar4 >> 1;
        if (uVar3 != 0) {
          uVar4 = uVar6 ^ 0xedb88320;
        }
        iVar9 = iVar9 + -1;
      } while (0 < iVar9);
      uVar13 = uVar13 - 1;
      *puVar8 = uVar4;
      puVar8 = puVar8 + -1;
      sVar10 = sVar14;
      pcVar1 = local_3c;
    } while (-1 < (int)uVar13);
    for (; 0 < (int)sVar10; sVar10 = sVar10 - 1) {
      local_1250[0] = local_e50[((local_1250[0] ^ (int)*pcVar1) & 0xff) - 0xff] ^ local_1250[0] >> 8
      ;
      pcVar1 = pcVar1 + 1;
    }
    if (local_1250[0] != uVar5) {
      pcVar12 = &UNK_005823ac;
      goto LAB_0042dbc4;
    }
    signal(0xf,(__sighandler_t)0x1);
    iVar9 = 0;
    signal(2,(__sighandler_t)0x1);
    signal(1,(__sighandler_t)0x1);
    signal(3,(__sighandler_t)0x1);
    prepare_upgrade();
    __s1 = (void *)mem_malloc(0x10000);
    if (local_38 == 0x7b) {
      pcVar12 = local_e40;
      local_e38 = '\0';
      local_e40[0] = ' ';
      local_e40[1] = 'n';
      local_e40[2] = 'o';
      local_e40[3] = 't';
      local_e3c[0] = ' ';
      local_e3c[1] = 'e';
      local_e3c[2] = 'r';
      local_e3c[3] = 'r';
      iVar11 = flash_Uboot_write(local_3c,0,sVar14,pcVar12);
      if (iVar11 != -1) goto LAB_0042df40;
LAB_0042e128:
      if (__s1 != (void *)0x0) {
        mem_free(__s1);
      }
      if (pcVar12 == (char *)0x0) {
        sprintf((char *)&local_1650,"/upgrade_info.htm?msg=%s",&DAT_005824ac);
        pcVar1 = (char *)&local_1650;
        iVar9 = 0;
        uVar7 = 2;
        goto LAB_0042dc14;
      }
      goto LAB_0042dbc4;
    }
    iVar11 = flash_Kernel_write(local_3c,0,sVar14);
    if (iVar11 == -2) {
      pcVar12 = "The file is too big!";
      goto LAB_0042e128;
    }
LAB_0042df40:
    sync();
    user_opt_log_add(param_1,&DAT_005823b8);
    sVar10 = sVar14;
    if (0x10000 < (int)sVar14) {
      sVar10 = 0x10000;
    }
    if ((__s1 != (void *)0x0) && (0 < (int)sVar10)) {
      uVar7._0_1_ = ' ';
      uVar7._1_1_ = 'n';
      uVar7._2_1_ = 'o';
      uVar7._3_1_ = 't';
LAB_0042df8c:
      do {
        pcVar16 = flash_Uboot_read;
        if (local_38 != 0x7b) {
          pcVar16 = flash_Kernel_read;
        }
        (*pcVar16)(__s1,iVar9,sVar10);
        pcVar1 = local_3c + iVar9;
        iVar11 = memcmp(__s1,pcVar1,sVar10);
        if (iVar11 == 0) {
          iVar9 = iVar9 + sVar10;
          sVar10 = sVar14 - iVar9;
          if (0x10000 < (int)sVar10) {
            sVar10 = 0x10000;
            goto LAB_0042df8c;
          }
        }
        else {
          if (local_38 == 0x7b) {
            local_e3c[0] = ' ';
            local_e3c[1] = 'e';
            local_e3c[2] = 'r';
            local_e3c[3] = 'r';
            local_e38 = '\0';
            local_e40 = (char  [4])uVar7;
            iVar11 = flash_Uboot_write(pcVar1,iVar9,sVar10,local_e40);
            if (iVar11 == -1) {
              pcVar12 = local_e40;
              goto LAB_0042e128;
            }
          }
          else {
            flash_Kernel_write(pcVar1,iVar9,sVar10);
          }
          sync();
        }
      } while (0 < (int)sVar10);
    }
    if (local_38 != 0x7b) {
      flash_erase_mtd("modules",0,0);
    }
    pcVar12 = (char *)0x0;
    if ((local_30 == 0) || (iVar9 = J_atoi(local_30), iVar9 != 0)) {
      set_action(8);
      jhl_gl_reboot_timer(500);
      goto LAB_0042e128;
    }
    if (local_34 != 0) {
      nvram_set("upgrade_version_name",local_34);
    }
    pcVar1 = acStack_a40;
    local_164c = 0xa6b9c9b3;
    local_1650 = 0xb6bcfdc9;
    local_1644 = 0xd0fac9f4;
    local_163e = 0;
    local_1648 = 0xc6d8d62c;
    local_1640 = 0x21a7;
    __format = 
    "<html><head><script type=\'text/javascript\'>function init(){alert(\'%s\');window.parent.top.unblockUI();top.window.location.reload();}</script></head><body onLoad=\'init();\'></body></html>"
    ;
    pcVar12 = (char *)&local_1650;
  }
  iVar9 = sprintf(pcVar1,__format,pcVar12);
  uVar7 = 4;
LAB_0042dc14:
  httpd_cgi_ret(param_1,pcVar1,iVar9,uVar7);
  return;
}

