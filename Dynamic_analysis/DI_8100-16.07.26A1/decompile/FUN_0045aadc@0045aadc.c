/* 
 * Function: FUN_0045aadc 
 * Address: 0x45aadc 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x413330(mem_malloc) 
 */

void FUN_0045aadc(int param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined4 *puVar6;
  int iVar7;
  size_t sVar8;
  int iVar9;
  undefined4 uVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  undefined1 *puVar15;
  int iVar16;
  size_t sVar17;
  int iVar18;
  code *pcVar19;
  undefined4 uStack_1a138;
  undefined4 uStack_1a134;
  undefined4 uStack_1a130;
  undefined4 uStack_1a12c;
  undefined4 uStack_1a128;
  undefined4 uStack_1a124;
  char acStack_1a038 [102400];
  undefined4 local_1038 [1024];
  char *local_38;
  char *local_34;
  char *local_30;
  
  memset(acStack_1a038,0,0x19000);
  pcVar5 = (char *)jhl_nv_get_def("rzglHost");
  local_38 = (char *)jhl_nv_get_def("rzglMac");
  local_34 = (char *)jhl_nv_get_def("rzglFip");
  local_30 = (char *)jhl_nv_get_def("rzglDns");
  puVar6 = (undefined4 *)mem_malloc(0x100000);
  if (puVar6 == (undefined4 *)0x0) {
    uStack_1a138 = 0xb3cdb5cf;
    uStack_1a134 = 0xedb4f6b3;
    uStack_1a12c = 0xd6b7a8b7;
    uStack_1a124 = 0x21e6b4;
    uStack_1a130 = 0xdece203a;
    uStack_1a128 = 0xdac4e4c5;
    pcVar19 = httpd_cgi_ret;
    pcVar5 = (char *)&uStack_1a138;
    puVar6 = (undefined4 *)0x17;
    iVar18 = 4;
  }
  else {
    puVar3 = puVar6;
    puVar4 = &DAT_00586f3c;
    do {
      puVar14 = puVar4;
      puVar13 = puVar3;
      uVar10 = puVar14[1];
      uVar12 = puVar14[2];
      *puVar13 = *puVar14;
      puVar13[1] = uVar10;
      uVar10 = puVar14[3];
      puVar13[2] = uVar12;
      puVar13[3] = uVar10;
      puVar3 = puVar13 + 4;
      puVar4 = puVar14 + 4;
    } while (puVar14 + 4 != (undefined4 *)&UNK_00586f7c);
    uVar10 = puVar14[5];
    uVar1 = *(undefined1 *)((int)puVar14 + 0x19);
    uVar2 = *(undefined1 *)(puVar14 + 6);
    puVar13[4] = 0xd6b7277c;
    puVar13[5] = uVar10;
    *(undefined1 *)((int)puVar13 + 0x19) = uVar1;
    *(undefined1 *)(puVar13 + 6) = uVar2;
    memset(acStack_1a038,0,0x19000);
    strncpy(acStack_1a038,pcVar5,0x18fff);
    iVar7 = split_string(acStack_1a038,0x2c,local_1038,1000);
    sVar17 = 0xfffb7;
    iVar18 = 0x49;
    iVar16 = 0;
    if (0 < iVar7) {
      puVar15 = &stack0x00005ec8;
      do {
        while( true ) {
          iVar16 = iVar16 + 1;
          if ((int)sVar17 < 800) goto LAB_0045ad60;
          pcVar5 = *(char **)(puVar15 + -0x6f00);
          puVar15 = puVar15 + 4;
          sVar8 = strlen(pcVar5);
          if (sVar8 < 2) break;
          iVar9 = snprintf((char *)((int)puVar6 + iVar18),sVar17,"{t:host,v:%s}\r\n",pcVar5);
          iVar11 = sVar17 - 1;
          if (iVar9 < (int)sVar17) {
            iVar11 = iVar9;
          }
          iVar18 = iVar18 + iVar11;
          sVar17 = sVar17 - iVar11;
          if (iVar7 <= iVar16) goto LAB_0045ad60;
        }
      } while (iVar16 < iVar7);
    }
LAB_0045ad60:
    iVar16 = snprintf((char *)((int)puVar6 + iVar18),sVar17,&DAT_00586f98);
    iVar7 = sVar17 - 1;
    if (iVar16 < (int)sVar17) {
      iVar7 = iVar16;
    }
    iVar18 = iVar18 + iVar7;
    sVar17 = sVar17 - iVar7;
    memset(acStack_1a038,0,0x19000);
    strncpy(acStack_1a038,local_38,0x18fff);
    iVar7 = split_string(acStack_1a038,0x2c,local_1038,1000);
    iVar16 = 0;
    if (0 < iVar7) {
      puVar15 = &stack0x00005ec8;
      do {
        while( true ) {
          iVar16 = iVar16 + 1;
          if ((int)sVar17 < 600) goto LAB_0045ae88;
          pcVar5 = *(char **)(puVar15 + -0x6f00);
          puVar15 = puVar15 + 4;
          sVar8 = strlen(pcVar5);
          if (sVar8 < 2) break;
          iVar9 = snprintf((char *)((int)puVar6 + iVar18),sVar17,"{t:mac,v:%s}\r\n",pcVar5);
          iVar11 = sVar17 - 1;
          if (iVar9 < (int)sVar17) {
            iVar11 = iVar9;
          }
          iVar18 = iVar18 + iVar11;
          sVar17 = sVar17 - iVar11;
          if (iVar7 <= iVar16) goto LAB_0045ae88;
        }
      } while (iVar16 < iVar7);
    }
LAB_0045ae88:
    iVar16 = snprintf((char *)((int)puVar6 + iVar18),sVar17,&DAT_00586ff4);
    iVar7 = sVar17 - 1;
    if (iVar16 < (int)sVar17) {
      iVar7 = iVar16;
    }
    iVar18 = iVar18 + iVar7;
    sVar17 = sVar17 - iVar7;
    memset(acStack_1a038,0,0x19000);
    strncpy(acStack_1a038,local_34,0x18fff);
    iVar7 = split_string(acStack_1a038,0x2c,local_1038,1000);
    iVar16 = 0;
    if (0 < iVar7) {
      puVar15 = &stack0x00005ec8;
      do {
        while( true ) {
          iVar16 = iVar16 + 1;
          if ((int)sVar17 < 400) goto LAB_0045afb0;
          pcVar5 = *(char **)(puVar15 + -0x6f00);
          puVar15 = puVar15 + 4;
          sVar8 = strlen(pcVar5);
          if (sVar8 < 2) break;
          iVar9 = snprintf((char *)((int)puVar6 + iVar18),sVar17,"{t:fip,v:%s}\r\n",pcVar5);
          iVar11 = sVar17 - 1;
          if (iVar9 < (int)sVar17) {
            iVar11 = iVar9;
          }
          iVar18 = iVar18 + iVar11;
          sVar17 = sVar17 - iVar11;
          if (iVar7 <= iVar16) goto LAB_0045afb0;
        }
      } while (iVar16 < iVar7);
    }
LAB_0045afb0:
    iVar16 = snprintf((char *)((int)puVar6 + iVar18),sVar17,&DAT_0058704c);
    iVar7 = sVar17 - 1;
    if (iVar16 < (int)sVar17) {
      iVar7 = iVar16;
    }
    iVar18 = iVar18 + iVar7;
    sVar17 = sVar17 - iVar7;
    memset(acStack_1a038,0,0x19000);
    strncpy(acStack_1a038,local_30,0x18fff);
    iVar7 = split_string(acStack_1a038,0x2c,local_1038,1000);
    iVar16 = 0;
    if (0 < iVar7) {
      puVar15 = &stack0x00005ec8;
      do {
        while( true ) {
          iVar16 = iVar16 + 1;
          if ((int)sVar17 < 200) goto LAB_0045b0d8;
          pcVar5 = *(char **)(puVar15 + -0x6f00);
          puVar15 = puVar15 + 4;
          sVar8 = strlen(pcVar5);
          if (sVar8 < 2) break;
          iVar9 = snprintf((char *)((int)puVar6 + iVar18),sVar17,"{t:dns,v:%s}\r\n",pcVar5);
          iVar11 = sVar17 - 1;
          if (iVar9 < (int)sVar17) {
            iVar11 = iVar9;
          }
          iVar18 = iVar18 + iVar11;
          sVar17 = sVar17 - iVar11;
          if (iVar7 <= iVar16) goto LAB_0045b0d8;
        }
      } while (iVar16 < iVar7);
    }
LAB_0045b0d8:
    pcVar19 = httpd_send_mime_file;
    pcVar5 = "application/binary-file";
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffd;
  }
  (*pcVar19)(param_1,pcVar5,puVar6,iVar18);
  return;
}

