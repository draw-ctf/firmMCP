/* 
 * Function: dnsc_list_data 
 * Address: 0x45f834 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

void dnsc_list_data(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  undefined4 uVar9;
  int iVar10;
  undefined1 auStack_1d0 [31];
  char local_1b1 [257];
  undefined4 local_b0;
  char local_ac [8];
  char local_a4 [4];
  char local_a0 [4];
  char local_9c [4];
  char local_98;
  undefined4 *local_30;
  undefined4 *local_2c;
  
  iVar2 = nvram_match_def("dnsEn",&DAT_00584bf0);
  bVar1 = false;
  if (iVar2 == 0) {
    puVar3 = (undefined1 *)mem_malloc(0x100000);
    if (puVar3 == (undefined1 *)0x0) {
      uVar9 = 0x18;
      local_b0._0_1_ = '{';
      local_b0._1_1_ = '\"';
      local_b0._2_1_ = 'e';
      local_b0._3_1_ = 'r';
      local_98 = '\0';
      local_ac[0] = 'r';
      local_ac[1] = '\"';
      local_ac[2] = ':';
      local_ac[3] = '\"';
      local_ac[4] = 'm';
      local_ac[5] = 'e';
      local_ac[6] = 'm';
      local_ac[7] = '_';
      local_a4[0] = 'm';
      local_a4[1] = 'a';
      local_a4[2] = 'l';
      local_a4[3] = 'l';
      local_a0[0] = 'o';
      local_a0[1] = 'c';
      local_a0[2] = ' ';
      local_a0[3] = 'e';
      local_9c[0] = 'r';
      local_9c[1] = 'r';
      local_9c[2] = '\"';
      local_9c[3] = '}';
    }
    else {
      local_30 = (undefined4 *)mem_malloc(0x80000);
      if (local_30 == (undefined4 *)0x0) {
        uVar9 = 0x18;
        local_98 = '\0';
        local_ac[4] = 'm';
        local_ac[5] = 'e';
        local_ac[6] = 'm';
        local_ac[7] = '_';
        local_a4[0] = 'm';
        local_a4[1] = 'a';
        local_a4[2] = 'l';
        local_a4[3] = 'l';
        local_a0[0] = 'o';
        local_a0[1] = 'c';
        local_a0[2] = ' ';
        local_a0[3] = 'e';
        local_9c[0] = 'r';
        local_9c[1] = 'r';
        local_9c[2] = '\"';
        local_9c[3] = '}';
      }
      else {
        *local_30 = 4;
        local_30[3] = 3;
        local_30[1] = 0x80000;
        iVar2 = jianhl_order_opt_fun(local_30,0x80000);
        if (iVar2 == 0) {
          iVar2 = 1;
          local_2c = local_30 + 4;
          puVar3[1] = 0;
          *puVar3 = 0x5b;
          iVar10 = 0;
          piVar8 = local_30 + 6;
          if (0 < (int)local_30[5]) {
            do {
              iVar7 = 0;
              if (0x100000 - iVar2 < 100) {
                if (bVar1) {
                  iVar2 = iVar2 + -1;
                }
                goto LAB_0045fa80;
              }
              piVar5 = (int *)((int)piVar8 + piVar8[1] + 0x14);
              iVar6 = 0;
              if (0 < *piVar8) {
                do {
                  iVar6 = iVar6 + 1;
                  uVar9 = IpToStr(auStack_1d0,*piVar5);
                  piVar5 = piVar5 + 1;
                  iVar4 = sprintf(local_1b1 + 1 + iVar7,"%s,",uVar9);
                  iVar7 = iVar7 + iVar4;
                } while (iVar6 < *piVar8);
              }
              local_1b1[iVar7] = '\0';
              iVar10 = iVar10 + 1;
              iVar7 = sprintf(puVar3 + iVar2,"{\"n\":\"%s\",\"i\":\"%s\",\"t\":%lu,\"d\":%u},",
                              piVar8 + 5,local_1b1 + 1,piVar8[4],piVar8[2]);
              iVar2 = iVar2 + iVar7;
              bVar1 = true;
              piVar8 = piVar5;
            } while (iVar10 < (int)local_2c[1]);
            iVar2 = iVar2 + -1;
          }
LAB_0045fa80:
          puVar3[iVar2] = 0x5d;
          (puVar3 + iVar2)[1] = 0;
          mem_free(local_30);
          httpd_cgi_ret(param_1,puVar3,iVar2 + 1,8);
          return;
        }
        uVar9 = 0x17;
        local_9c[0] = 'e';
        local_9c[1] = '\"';
        local_9c[2] = '}';
        local_9c[3] = '\0';
        local_ac[4] = 'g';
        local_ac[5] = 'e';
        local_ac[6] = 't';
        local_ac[7] = '_';
        local_a4[0] = 'o';
        local_a4[1] = 'p';
        local_a4[2] = 't';
        local_a4[3] = ' ';
        local_a0[0] = 'f';
        local_a0[1] = 'a';
        local_a0[2] = 'l';
        local_a0[3] = 's';
      }
      builtin_strncpy(local_ac,"r\":\"",4);
      local_b0._0_1_ = '{';
      local_b0._1_1_ = '\"';
      local_b0._2_1_ = 'e';
      local_b0._3_1_ = 'r';
      if (puVar3 != (undefined1 *)0x0) {
        mem_free(puVar3);
      }
      if (local_30 != (undefined4 *)0x0) {
        mem_free(local_30);
      }
    }
  }
  else {
    uVar9 = 2;
    local_b0._2_2_ = (ushort)local_b0._3_1_ << 8;
    local_b0._0_2_ = 0x5d5b;
  }
  httpd_cgi_ret(param_1,&local_b0,uVar9,4);
  return;
}

