/* 
 * Function: FUN_004696f8 
 * Address: 0x4696f8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_004696f8(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  char *pcVar10;
  undefined4 uVar11;
  undefined4 local_2828 [4];
  undefined4 local_2818;
  undefined4 local_2814;
  undefined4 local_2810;
  undefined2 local_280c;
  undefined1 local_280a;
  
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  pcVar2 = (char *)httpd_get_parm(param_1,"path");
  uVar11 = 0;
  iVar3 = httpd_get_parm(param_1,"time_h");
  iVar4 = httpd_get_parm(param_1,"time_m");
  pcVar5 = (char *)httpd_get_parm(param_1,"usblogd_en");
  printf("time_h=[%s]time_m=[%s]\n",iVar3,iVar4);
  if (pcVar1 != (char *)0x0) {
    iVar6 = strcmp(pcVar1,"del");
    if (iVar6 != 0) {
      iVar6 = strcmp(pcVar1,"set");
      if (iVar6 != 0) goto LAB_004698ec;
    }
    iVar6 = strcmp(pcVar1,"del");
    if (iVar6 == 0) {
      if (pcVar2 != (char *)0x0) {
        iVar3 = remove(pcVar2);
        if (iVar3 == 0) {
          puVar7 = &DAT_0058859c;
        }
        else {
          puVar7 = &DAT_005884f4;
        }
        local_280a = 0;
        local_2828[0] = 0x6572227b;
        local_2828[1] = puVar7[1];
        local_2828[3] = puVar7[3];
        local_2818 = puVar7[4];
        local_2828[2] = puVar7[2];
        local_2814 = puVar7[5];
        local_2810 = puVar7[6];
        local_280c = *(undefined2 *)(puVar7 + 7);
        httpd_cgi_ret(param_1,local_2828,0x1e,4);
        return;
      }
      pcVar1 = "{\"ret\":1,\"err\":\"the path of file to del is blank\"}";
      pcVar2 = (char *)local_2828;
      do {
        pcVar10 = pcVar2;
        pcVar5 = pcVar1;
        uVar11 = *(undefined4 *)(pcVar5 + 4);
        uVar8 = *(undefined4 *)(pcVar5 + 8);
        uVar9 = *(undefined4 *)(pcVar5 + 0xc);
        *(undefined4 *)pcVar10 = *(undefined4 *)pcVar5;
        *(undefined4 *)(pcVar10 + 4) = uVar11;
        *(undefined4 *)(pcVar10 + 8) = uVar8;
        *(undefined4 *)(pcVar10 + 0xc) = uVar9;
        pcVar2 = pcVar10 + 0x10;
        pcVar1 = pcVar5 + 0x10;
      } while (pcVar5 + 0x10 != "\"}");
      uVar11 = 0x32;
      pcVar10[0x12] = pcVar5[0x12];
      pcVar2[0] = '\"';
      pcVar2[1] = '}';
    }
    else {
      iVar6 = strcmp(pcVar1,"set");
      if (iVar6 != 0) goto LAB_0046993c;
      if (((iVar3 != 0) && (iVar4 != 0)) && (pcVar5 != (char *)0x0)) {
        iVar6 = strcmp(pcVar5,"1");
        if (iVar6 == 0) {
          pcVar1 = "1";
        }
        else {
          pcVar1 = "0";
        }
        nvram_set("usblogd_en",pcVar1);
        nvram_set("usblog_time_h",iVar3);
        nvram_set("usblog_time_m",iVar4);
        jhl_parm_commit();
        usblogd_check_restart();
        local_2828[0] = 0x6572227b;
        local_2828[1] = 0x303a2274;
        local_2828[3] = 0x223a2272;
        local_2818 = 0xc3d6e8c9;
        local_2828[2] = 0x7265222c;
        local_2814 = 0xa6b9c9b3;
        local_2810 = CONCAT13(local_2810._3_1_,0x7d22);
        httpd_cgi_ret(param_1,local_2828,0x1a,4);
        return;
      }
      pcVar1 = "{\"ret\":1,\"err\":\"opt is set but time_m ,usblogd_en or time_h lost\"}";
      pcVar2 = (char *)local_2828;
      do {
        pcVar10 = pcVar2;
        pcVar5 = pcVar1;
        uVar11 = *(undefined4 *)(pcVar5 + 4);
        uVar8 = *(undefined4 *)(pcVar5 + 8);
        uVar9 = *(undefined4 *)(pcVar5 + 0xc);
        *(undefined4 *)pcVar10 = *(undefined4 *)pcVar5;
        *(undefined4 *)(pcVar10 + 4) = uVar11;
        *(undefined4 *)(pcVar10 + 8) = uVar8;
        *(undefined4 *)(pcVar10 + 0xc) = uVar9;
        pcVar2 = pcVar10 + 0x10;
        pcVar1 = pcVar5 + 0x10;
      } while (pcVar5 + 0x10 != "\"}");
      uVar11 = 0x42;
      pcVar10[0x12] = pcVar5[0x12];
      pcVar2[0] = '\"';
      pcVar2[1] = '}';
    }
    httpd_cgi_ret(param_1,local_2828,uVar11,4);
    return;
  }
LAB_004698ec:
  pcVar1 = "{\"ret\":1,\"err\":\"no opt or opt error\"}";
  pcVar2 = (char *)local_2828;
  do {
    pcVar10 = pcVar2;
    pcVar5 = pcVar1;
    uVar11 = *(undefined4 *)(pcVar5 + 4);
    uVar8 = *(undefined4 *)(pcVar5 + 8);
    uVar9 = *(undefined4 *)(pcVar5 + 0xc);
    *(undefined4 *)pcVar10 = *(undefined4 *)pcVar5;
    *(undefined4 *)(pcVar10 + 4) = uVar11;
    *(undefined4 *)(pcVar10 + 8) = uVar8;
    *(undefined4 *)(pcVar10 + 0xc) = uVar9;
    pcVar2 = pcVar10 + 0x10;
    pcVar1 = pcVar5 + 0x10;
  } while (pcVar5 + 0x10 != "ror\"}");
  uVar11 = 0x25;
  *(undefined2 *)(pcVar10 + 0x14) = *(undefined2 *)(pcVar5 + 0x14);
  pcVar2[0] = 'r';
  pcVar2[1] = 'o';
  pcVar2[2] = 'r';
  pcVar2[3] = '\"';
LAB_0046993c:
  httpd_cgi_ret(param_1,local_2828,uVar11,4);
  return;
}

