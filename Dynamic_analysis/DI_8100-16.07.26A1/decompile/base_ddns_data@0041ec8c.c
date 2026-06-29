/* 
 * Function: base_ddns_data 
 * Address: 0x41ec8c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void base_ddns_data(undefined4 param_1)

{
  char cVar1;
  undefined1 *puVar2;
  char **ppcVar3;
  int iVar4;
  char *__s;
  undefined4 uVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  ulong uVar10;
  tm *ptVar11;
  char *pcVar12;
  int iVar13;
  int iVar14;
  char acStack_35840 [8];
  char acStack_35838 [10239];
  char cStack_33039;
  undefined2 uStack_33038;
  undefined1 auStack_33036 [102397];
  undefined1 uStack_1a039;
  undefined2 auStack_1a038 [41980];
  undefined1 auStack_5840 [18440];
  char local_1038 [1024];
  char local_c38 [1024];
  char acStack_838 [128];
  char acStack_7b8 [256];
  char local_6b8 [256];
  stat sStack_5b8;
  char *local_520;
  char *local_51c;
  undefined4 local_518;
  char *local_514;
  undefined4 local_510;
  undefined4 local_50c;
  undefined4 local_508;
  undefined4 local_504;
  undefined4 local_500;
  char acStack_4f0 [32];
  undefined4 local_4d0;
  undefined4 local_4cc;
  undefined4 local_4c8;
  undefined4 local_4c4;
  undefined4 local_4c0;
  undefined4 local_4bc;
  undefined4 local_4b8;
  undefined4 local_4b4;
  char acStack_4b0 [1024];
  undefined1 auStack_b0 [32];
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  char *local_70;
  ulong local_6c;
  int local_68;
  undefined2 *local_64;
  undefined4 *local_60;
  char *local_5c;
  char *local_58;
  undefined4 *local_54;
  char *local_50;
  char *local_4c;
  undefined1 *local_48;
  char *local_44;
  stat *local_40;
  char *local_3c;
  char *local_38;
  char **local_34;
  ulong *local_30;
  char **local_2c;
  
  pcVar12 = acStack_35840;
  local_4d0 = 0;
  local_4cc = 0;
  local_4c8 = 0;
  local_4c4 = 0;
  local_4c0 = 0;
  local_4bc = 0;
  local_4b8 = 0;
  local_4b4 = 0;
  memset(acStack_4b0,0,0x400);
  local_68 = 0;
  iVar4 = sq_file_get_max_wan();
  iVar14 = 0;
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    acStack_35840[0] = '{';
    acStack_35840[1] = '}';
    acStack_35840[2] = '\0';
    iVar4 = 2;
    uVar5 = 4;
    goto LAB_0041f4a0;
  }
  iVar13 = 0;
  if (iVar4 < 1) {
LAB_0041f428:
    uStack_33038 = 0x20;
  }
  else {
    local_44 = acStack_838;
    local_34 = &local_70;
    local_40 = &sStack_5b8;
    local_3c = acStack_7b8;
    local_30 = &local_6c;
    local_38 = local_44;
    local_2c = local_34;
    do {
      uVar5 = jhl_nvget("wan_ifname",iVar13);
      pcVar6 = (char *)nvram_get(uVar5);
      if (pcVar6 == (char *)0x0) {
        pcVar6 = "";
      }
      if (*pcVar6 == '\0') break;
      uVar5 = jhl_nvget("wan_down",iVar13);
      pcVar7 = (char *)nvram_get(uVar5);
      if (((pcVar7 == (char *)0x0) || (iVar8 = strcmp(pcVar7,PTR_s_1_005cfabc), iVar8 != 0)) &&
         (iVar8 = jhl_iface_link_up_check(pcVar6,iVar13), iVar8 == 0)) {
        iVar8 = sprintf(auStack_33036 + iVar14 + -2,"{\"iface\":%d,\"ifname\":\"%s\"",iVar13,pcVar6)
        ;
        iVar8 = iVar14 + iVar8;
        iVar14 = iVar8 + 2;
        auStack_33036[iVar8 + -2] = 0x7d;
        auStack_33036[iVar8] = 0;
        auStack_33036[iVar8 + -1] = 0x2c;
        uVar5 = jhl_nvget("wan_ddnsx",iVar13);
        pcVar6 = (char *)nvram_get(uVar5);
        if (pcVar6 == (char *)0x0) {
          pcVar6 = "";
        }
        if (*pcVar6 != '\0') {
          strncpy(acStack_35838,pcVar6,0x2800);
          if (acStack_35838[0] != '\0') {
            local_50 = local_6b8;
            local_48 = auStack_5840;
            local_5c = local_1038;
            local_60 = (undefined4 *)acStack_4b0;
            local_64 = auStack_1a038;
            local_58 = local_c38;
            local_54 = &local_90;
            pcVar6 = acStack_35838;
            local_4c = local_50;
            do {
              pcVar7 = strchr(pcVar6,0x3c);
              if (pcVar7 != (char *)0x0) {
                *pcVar7 = '\0';
                pcVar7 = pcVar7 + 1;
              }
              iVar8 = split_string(pcVar6,0x7c,&local_520,9);
              if (iVar8 == 9) {
                iVar8 = atoi(local_520);
                iVar9 = strcmp(local_51c,"oray");
                if (iVar9 == 0) {
                  sprintf(acStack_4f0,"orayddnsx%d_%d",iVar13,iVar8);
                  sprintf((char *)&local_4d0,"/var/lib/mdu/domainfile%d_%d.url",iVar13,iVar8);
                  iVar9 = 0x35790;
                  pcVar6 = "/var/lig/mdu/orayusertype%d_%d";
                }
                else {
                  iVar9 = 0x35350;
                  pcVar6 = "ddnsx%d_%d";
                }
                sprintf(pcVar12 + iVar9,pcVar6,iVar13,iVar8);
                sprintf(local_44,"/var/lib/mdu/%s.msg",acStack_4f0);
                puVar2 = local_48;
                *(undefined2 *)(local_48 + 0x4c08) = 0x20;
                *(undefined2 *)(puVar2 + 0x4808) = 0x20;
                f_read_string(local_44,local_50,0x100);
                if (local_48[0x5188] != '\0') {
                  iVar9 = stat(local_44,local_40);
                  if ((iVar9 == 0) && (0x386d4380 < *(uint *)(local_48 + 0x52d0))) {
                    ptVar11 = localtime(&(local_40->st_ctim).tv_sec);
                    strftime(local_3c,0x100,"%F %H:%M:%S ",ptVar11);
                    uVar5 = get_json_data(local_50);
                    sprintf(local_1038,"%s %s",local_3c,uVar5);
                  }
                  else {
                    pcVar6 = (char *)get_json_data(local_6b8);
                    strcpy(local_1038,pcVar6);
                  }
                }
                sprintf(local_38,"/var/lib/mdu/%s.cache",acStack_4f0);
                f_read_string(local_38,local_4c,0x100);
                if (local_6b8[0] != '\0') {
                  uVar10 = strtoul(local_4c,local_34,10);
                  ppcVar3 = local_34;
                  pcVar6 = *local_34;
                  *local_30 = uVar10;
                  cVar1 = *pcVar6;
                  *ppcVar3 = pcVar6 + 1;
                  if (cVar1 == ',') {
                    if (uVar10 < 0x386d4381) {
                      pcVar6 = (char *)get_json_data(*local_2c);
                      strcpy(local_c38,pcVar6);
                    }
                    else {
                      ptVar11 = localtime((time_t *)local_30);
                      strftime(local_3c,0x100,"%F %H:%M:%S: ",ptVar11);
                      uVar5 = get_json_data(*local_34);
                      sprintf(local_c38,"%s %s",local_3c,uVar5);
                    }
                  }
                }
                memset(acStack_4b0,0,0x400);
                local_90 = 0;
                local_8c = 0;
                local_88 = 0;
                local_84 = 0;
                local_80 = 0;
                local_7c = 0;
                local_78 = 0;
                local_74 = 0;
                iVar9 = strcmp(local_51c,"oray");
                if (iVar9 == 0) {
                  f_read_string(&local_4d0,acStack_4b0,0x400);
                  f_read_string(auStack_b0,&local_90,0x20);
                }
                else {
                  strcpy(acStack_4b0,local_514);
                }
                iVar8 = sprintf((char *)((int)local_64 + local_68),
                                "{\"wans\":%d,\"id\":%d,\"serv\":\"%s\",\"user\":\"%s\",\"host\":\"%s\",\"wild\":\"%s\",\"mx\":\"%s\",\"bmx\":\"%s\",\"cust\":\"%s\",\"ip\":\"%s\",\"msg\":\"%s\",\"state\":\"%s\",\"oray_type\":\"%s\"},"
                                ,iVar13,iVar8,local_51c,local_518,local_60,local_510,local_50c,
                                local_508,local_504,local_500,local_5c,local_58,local_54);
                local_68 = local_68 + iVar8;
              }
            } while ((pcVar7 != (char *)0x0) && (pcVar6 = pcVar7, *pcVar7 != '\0'));
          }
        }
      }
      iVar13 = iVar13 + 1;
    } while (iVar13 < iVar4);
    if (iVar14 == 0) goto LAB_0041f428;
    (&cStack_33039)[iVar14] = '\0';
  }
  if (local_68 != 0) {
    (&uStack_1a039)[local_68] = 0;
  }
  iVar4 = sprintf(__s,"{\"wans\":[%s],\"all\":[%s],\"ddns_show\":\"0\"}",&uStack_33038,auStack_1a038
                 );
  uVar5 = 8;
  pcVar12 = __s;
LAB_0041f4a0:
  httpd_cgi_ret(param_1,pcVar12,iVar4,uVar5);
  return;
}

