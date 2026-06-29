/* 
 * Function: arpstsfile_cgi 
 * Address: 0x43efb0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x42c770(find_file_head), 0x42c7c8(find_file_end), 0x43e9fc(arp_st_get) 
 */

void arpstsfile_cgi(int param_1)

{
  char cVar1;
  char cVar2;
  bool bVar3;
  byte *pbVar4;
  undefined1 *puVar5;
  char *pcVar6;
  byte bVar7;
  int iVar8;
  char *pcVar9;
  byte *pbVar10;
  char *pcVar11;
  char *pcVar12;
  int iVar13;
  char *pcVar14;
  char *pcVar15;
  char *pcVar16;
  undefined4 local_10a0;
  undefined4 local_109c;
  undefined4 local_1098;
  undefined4 local_1094;
  undefined4 local_1090;
  undefined4 local_108c;
  byte local_ca0 [1024];
  undefined4 local_8a0 [30];
  char acStack_828 [2048];
  
  iVar13 = *(int *)(param_1 + 0x19220);
  pbVar4 = (byte *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar13);
  if ((pbVar4 == (byte *)0x0) ||
     (puVar5 = (undefined1 *)
               find_file_end(param_1,pbVar4,iVar13 - ((int)pbVar4 - *(int *)(param_1 + 0x192a8))),
     puVar5 == (undefined1 *)0x0)) {
    sprintf((char *)&local_10a0,&DAT_00580454,"Error reading file");
  }
  else {
    *puVar5 = 0;
    if (*pbVar4 != 0) {
      do {
        memset(local_ca0,0,0x400);
        bVar7 = *pbVar4;
        iVar13 = 0;
        pbVar10 = local_ca0;
        while( true ) {
          if (((bVar7 == 0) || (bVar7 == 10)) || (bVar3 = 1000 < iVar13, bVar7 == 0xd))
          goto LAB_0043f0bc;
          *pbVar10 = bVar7;
          pbVar4 = pbVar4 + 1;
          pbVar10 = pbVar10 + 1;
          iVar13 = iVar13 + 1;
          if (bVar3) break;
          bVar7 = *pbVar4;
        }
        bVar7 = *pbVar4;
LAB_0043f0bc:
        if ((bVar7 == 10) || (bVar7 == 0xd)) {
          do {
            do {
              pbVar4 = pbVar4 + 1;
              bVar7 = *pbVar4;
            } while (bVar7 == 10);
          } while (bVar7 == 0xd);
          iVar13 = (uint)bVar7 << 0x18;
          if (local_ca0[0] == 0x7b) goto LAB_0043f228;
        }
        else {
          if (local_ca0[0] == 0x7b) {
LAB_0043f228:
            iVar13 = (uint)bVar7 << 0x18;
            if (pbVar10[-1] != 0x7d) goto LAB_0043f0e8;
            pbVar10[-1] = 0;
            iVar13 = split_string(local_ca0 + 1,0x2c,local_8a0,0x1e);
            pcVar14 = (char *)0x0;
            pcVar15 = (char *)0x0;
            pcVar6 = (char *)0x0;
            pcVar16 = (char *)0x0;
            pcVar9 = (char *)0x0;
            iVar8 = 0;
            if (0 < iVar13) {
              do {
                pcVar11 = (char *)local_8a0[iVar8];
                cVar2 = *pcVar11;
                if ((cVar2 == ' ') || (cVar2 == '\t')) {
                  do {
                    do {
                      pcVar12 = pcVar11;
                      pcVar11 = pcVar12 + 1;
                      cVar2 = *pcVar11;
                    } while (cVar2 == ' ');
                  } while (cVar2 == '\t');
                  cVar1 = pcVar12[2];
                }
                else {
                  cVar1 = pcVar11[1];
                }
                if (cVar1 == ':') {
                  switch(cVar2) {
                  case 'I':
                    pcVar14 = pcVar11 + 2;
                    break;
                  case 'M':
                    pcVar15 = pcVar11 + 2;
                    break;
                  case 'd':
                    pcVar16 = pcVar11 + 2;
                    break;
                  case 'n':
                    pcVar6 = pcVar11 + 2;
                    break;
                  case 't':
                    pcVar9 = pcVar11 + 2;
                  }
                }
                iVar8 = iVar8 + 1;
              } while (iVar8 < iVar13);
              if (((pcVar14 != (char *)0x0) && (pcVar15 != (char *)0x0)) && (pcVar16 != (char *)0x0)
                 ) {
                pcVar11 = "undefine";
                if (pcVar6 != (char *)0x0) {
                  pcVar11 = pcVar6;
                }
                pcVar6 = "1";
                if ((pcVar9 != (char *)0x0) && (iVar13 = strcmp(pcVar9,"only"), iVar13 == 0)) {
                  pcVar6 = "2";
                }
                arp_st_add(pcVar11,pcVar16,pcVar14,pcVar15,pcVar6);
              }
            }
            bVar7 = *pbVar4;
          }
          iVar13 = (uint)bVar7 << 0x18;
        }
LAB_0043f0e8:
      } while (iVar13 >> 0x18 != 0);
    }
    pcVar6 = (char *)mem_malloc(0x100000);
    if (pcVar6 == (char *)0x0) {
      local_10a0 = 0xb3cdb5cf;
      local_109c = 0xedb4f6b3;
      local_1094 = 0xd6b7a8b7;
      local_108c = 0x21e6b4;
      local_1098 = 0xdece203a;
      local_1090 = 0xdac4e4c5;
      httpd_cgi_ret(param_1,&local_10a0,0x17,4);
      return;
    }
    iVar13 = arp_st_get(pcVar6,0x100000);
    pcVar9 = pcVar6;
    if (iVar13 == 0) {
      pcVar9 = " ";
    }
    nvram_set("arp_st",pcVar9);
    jhl_parm_commit();
    if (pcVar6 != (char *)0x0) {
      mem_free(pcVar6);
    }
    local_10a0 = 0xbbbde1cc;
    local_109c = 0xa6b9c9b3;
    local_1098 = CONCAT22(local_1098._2_2_,0x21);
  }
  iVar13 = sprintf(acStack_828,&DAT_00583fb8,&local_10a0);
  httpd_cgi_ret(param_1,acStack_828,iVar13,4);
  return;
}

