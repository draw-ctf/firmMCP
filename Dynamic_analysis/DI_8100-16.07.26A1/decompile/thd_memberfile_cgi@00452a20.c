/* 
 * Function: thd_memberfile_cgi 
 * Address: 0x452a20 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void thd_memberfile_cgi(int param_1)

{
  char cVar1;
  char cVar2;
  bool bVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  char *pcVar7;
  char *pcVar8;
  undefined1 *puVar9;
  char *pcVar10;
  int iVar11;
  char *pcVar12;
  char *pcVar13;
  int iVar14;
  char *pcVar15;
  char *pcVar16;
  char *pcVar17;
  undefined4 local_18a8;
  undefined4 local_18a4;
  undefined2 local_18a0 [2];
  char local_189c [1012];
  char local_14a8 [5];
  char local_14a3 [5115];
  undefined4 local_a8 [30];
  char *local_30;
  
  pcVar15 = "Error reading file";
  pcVar7 = (char *)mem_malloc(0x100000);
  if (pcVar7 == (char *)0x0) {
    local_18a8._0_1_ = 'm';
    local_18a8._1_1_ = 'e';
    local_18a8._2_1_ = 'm';
    local_18a8._3_1_ = ' ';
    local_189c[0] = 'r';
    local_189c[1] = 'r';
    local_189c[2] = '!';
    local_189c[3] = '\0';
    local_18a4._0_1_ = 'm';
    local_18a4._1_1_ = 'a';
    local_18a4._2_1_ = 'l';
    local_18a4._3_1_ = 'l';
    local_18a0[0]._0_1_ = 'o';
    local_18a0[0]._1_1_ = 'c';
    local_18a0[1]._0_1_ = ' ';
    local_18a0[1]._1_1_ = 'e';
    httpd_cgi_ret(param_1,&local_18a8,0xf,4);
    return;
  }
  iVar14 = *(int *)(param_1 + 0x19220);
  pcVar8 = (char *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar14);
  if (pcVar8 != (char *)0x0) {
    puVar9 = (undefined1 *)
             find_file_end(param_1,pcVar8,iVar14 - ((int)pcVar8 - *(int *)(param_1 + 0x192a8)));
    if (puVar9 != (undefined1 *)0x0) {
      *puVar9 = 0;
      if (*pcVar8 != '\0') {
        do {
          memset(local_14a8,0,0x1400);
          cVar2 = *pcVar8;
          iVar14 = 0;
          pcVar15 = local_14a8;
          while( true ) {
            if (((cVar2 == '\0') || (cVar2 == '\n')) || (bVar3 = 1000 < iVar14, cVar2 == '\r'))
            goto joined_r0x00452b64;
            *pcVar15 = cVar2;
            pcVar8 = pcVar8 + 1;
            pcVar15 = pcVar15 + 1;
            iVar14 = iVar14 + 1;
            if (bVar3) break;
            cVar2 = *pcVar8;
          }
          cVar2 = *pcVar8;
joined_r0x00452b64:
          while ((cVar2 == '\n' || (cVar2 == '\r'))) {
            pcVar8 = pcVar8 + 1;
            cVar2 = *pcVar8;
          }
          iVar14 = memcmp(local_14a8,"gids:",5);
          if (iVar14 == 0) {
            pcVar10 = local_14a3;
            cVar2 = local_14a3[0];
            while (cVar2 != '\0') {
              if ((cVar2 == '\n') || (cVar2 == '\r')) {
                *pcVar10 = '\0';
                break;
              }
              pcVar10 = pcVar10 + 1;
              cVar2 = *pcVar10;
            }
            thd_group_str_add();
          }
          if ((local_14a8[0] == '{') && (pcVar15[-1] == '}')) {
            pcVar15[-1] = '\0';
            iVar14 = split_string(local_14a8 + 1,0x2c,local_a8,0x1e);
            pcVar17 = (char *)0x0;
            pcVar10 = (char *)0x0;
            local_30 = (char *)0x0;
            pcVar15 = (char *)0x0;
            pcVar16 = (char *)0x0;
            iVar11 = 0;
            if (0 < iVar14) {
              do {
                pcVar12 = (char *)local_a8[iVar11];
                cVar2 = *pcVar12;
                if ((cVar2 == ' ') || (cVar2 == '\t')) {
                  do {
                    do {
                      pcVar13 = pcVar12;
                      pcVar12 = pcVar13 + 1;
                      cVar2 = *pcVar12;
                    } while (cVar2 == ' ');
                  } while (cVar2 == '\t');
                  cVar1 = pcVar13[2];
                }
                else {
                  cVar1 = pcVar12[1];
                }
                if (cVar1 == ':') {
                  switch(cVar2) {
                  case 'd':
                    pcVar10 = pcVar12 + 2;
                    break;
                  case 'g':
                    pcVar16 = pcVar12 + 2;
                    break;
                  case 'i':
                    pcVar15 = pcVar12 + 2;
                    break;
                  case 'n':
                    pcVar17 = pcVar12 + 2;
                    break;
                  case 't':
                    local_30 = pcVar12 + 2;
                  }
                }
                iVar11 = iVar11 + 1;
              } while (iVar11 < iVar14);
              if ((((pcVar17 != (char *)0x0) && (pcVar10 != (char *)0x0)) &&
                  (pcVar16 != (char *)0x0)) && (pcVar15 != (char *)0x0)) {
                uVar6 = J_atoi(pcVar15);
                uVar4 = J_atoi(pcVar16);
                if (local_30 == (char *)0x0) {
                  cVar2 = *pcVar10;
                  pcVar15 = pcVar10;
                  while (cVar2 != '\0') {
                    if (cVar2 == '[') {
                      *pcVar15 = ',';
                    }
                    else if (cVar2 == ']') {
                      *pcVar15 = ';';
                    }
                    pcVar15 = pcVar15 + 1;
                    if (pcVar15 == (char *)0x0) break;
                    cVar2 = *pcVar15;
                  }
                  thd_member_add2(uVar6,uVar4,pcVar17,pcVar10);
                }
                else {
                  uVar5 = J_atoi(local_30);
                  thd_member_add(uVar6,uVar4,pcVar17,pcVar10,uVar5);
                }
              }
            }
          }
        } while (*pcVar8 != '\0');
      }
      iVar14 = thd_member_get(pcVar7,0x100000);
      pcVar8 = pcVar7;
      if (iVar14 == 0) {
        pcVar8 = "";
      }
      pcVar15 = (char *)0x0;
      jhl_parm_set("thd_member2",pcVar8);
      jhl_parm_commit();
    }
  }
  mem_free(pcVar7);
  if (pcVar15 == (char *)0x0) {
    local_18a8 = 0xbbbde1cc;
    local_18a4 = 0xa6b9c9b3;
    local_18a0[0] = 0x21;
    httpd_cgi_ret(param_1,&local_18a8,9,4);
    return;
  }
  iVar14 = sprintf((char *)&local_18a8,&DAT_00580454,pcVar15);
  httpd_cgi_ret(param_1,&local_18a8,iVar14,4);
  return;
}

