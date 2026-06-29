/* 
 * Function: FUN_00469444 
 * Address: 0x469444 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4691b8(get_usb_mount_dir) 
 */

void FUN_00469444(undefined4 param_1)

{
  undefined *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined **ppuVar9;
  undefined4 *puVar10;
  char *pcVar11;
  char acStack_2b30 [256];
  undefined1 auStack_2a30 [256];
  char acStack_2930 [10240];
  stat sStack_130;
  undefined4 local_98 [28];
  
  memset(acStack_2b30,0,0x100);
  memset(auStack_2a30,0,0x100);
  memset(acStack_2930,0,0x2800);
  puVar10 = local_98;
  ppuVar9 = &PTR_DAT_005d4abc;
  do {
    puVar1 = *ppuVar9;
    puVar6 = ppuVar9[1];
    puVar7 = ppuVar9[2];
    puVar8 = ppuVar9[3];
    ppuVar9 = ppuVar9 + 4;
    *puVar10 = puVar1;
    puVar10[1] = puVar6;
    puVar10[2] = puVar7;
    puVar10[3] = puVar8;
    puVar10 = puVar10 + 4;
  } while (ppuVar9 != (undefined **)0x5d4b2c);
  puVar2 = (undefined2 *)nvram_get("usblogd_en");
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = &DAT_00584bf0;
  }
  puVar1 = (undefined *)nvram_get("usblog_time_h");
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &DAT_005827ec;
  }
  puVar6 = (undefined *)nvram_get("usblog_time_m");
  if (puVar6 == (undefined *)0x0) {
    puVar6 = &DAT_00588478;
  }
  iVar3 = sprintf(acStack_2930,
                  "{\"usblogd_en\":\"%s\",\"time_h\":\"%s\",\"time_m\":\"%s\",\"list\":\"",puVar2,
                  puVar1,puVar6);
  iVar4 = get_usb_mount_dir(auStack_2a30,0x100);
  if (iVar4 != 0) {
    iVar4 = 0xd;
    pcVar11 = acStack_2b30;
    do {
      while( true ) {
        sprintf(acStack_2b30,"%s/%s",auStack_2a30,*(undefined4 *)(pcVar11 + 0x2a9c),puVar6);
        memset(&sStack_130,0,0x98);
        iVar5 = stat(acStack_2b30,&sStack_130);
        if (iVar5 == 0) break;
        puVar6 = (undefined *)0x0;
        iVar5 = sprintf(acStack_2930 + iVar3,"%s|%s|%d<",*(undefined4 *)(pcVar11 + 0x2a98),
                        acStack_2b30,0);
        iVar4 = iVar4 + -1;
        iVar3 = iVar3 + iVar5;
        pcVar11 = pcVar11 + 8;
        if (iVar4 < 0) goto LAB_00469688;
      }
      iVar4 = iVar4 + -1;
      puVar6 = (undefined *)sStack_130.st_atim.tv_sec;
      iVar5 = sprintf(acStack_2930 + iVar3,"%s|%s|%ld<",*(undefined4 *)(pcVar11 + 0x2a98),
                      acStack_2b30,sStack_130.st_atim.tv_sec);
      iVar3 = iVar3 + iVar5;
      pcVar11 = pcVar11 + 8;
    } while (-1 < iVar4);
  }
LAB_00469688:
  acStack_2930[iVar3] = '\"';
  acStack_2930[iVar3 + 2] = '\0';
  acStack_2930[iVar3 + 1] = '}';
  httpd_cgi_ret(param_1,acStack_2930,iVar3 + 2,4);
  return;
}

