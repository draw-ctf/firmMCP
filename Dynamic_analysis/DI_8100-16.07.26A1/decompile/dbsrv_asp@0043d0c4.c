/* 
 * Function: dbsrv_asp 
 * Address: 0x43d0c4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x43ce80(dbsrv_data) 
 */

void dbsrv_asp(undefined4 param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  char *pcVar3;
  char *__s2;
  char *__src;
  char *pcVar4;
  int iVar5;
  char *__s1;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  char local_cf8 [2048];
  undefined4 local_4f8 [300];
  char *local_48 [6];
  int local_30;
  
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_00583d3c);
  __s2 = (char *)httpd_get_parm(param_1,"port");
  __src = (char *)httpd_get_parm(param_1,&DAT_00583d40);
  pcVar4 = (char *)httpd_get_parm(param_1,"en");
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "0";
  }
  iVar5 = strcmp(pcVar4,"1");
  if (iVar5 != 0) {
    pcVar4 = "0";
  }
  local_30 = 0;
  __s1 = (char *)nvram_get("logudp_en");
  if (__s1 == (char *)0x0) {
LAB_0043d448:
    nvram_set("logudp_en",pcVar4);
    local_30 = 1;
  }
  else {
    iVar5 = strcmp(__s1,pcVar4);
    if (iVar5 != 0) goto LAB_0043d448;
  }
  if (pcVar3 != (char *)0x0) {
    pcVar4 = (char *)nvram_get("logudp_srv");
    if (pcVar4 != (char *)0x0) {
      iVar5 = strcmp(pcVar4,pcVar3);
      if (iVar5 == 0) goto LAB_0043d228;
    }
    local_30 = local_30 + 1;
    nvram_set("logudp_srv",pcVar3);
  }
LAB_0043d228:
  if (__s2 != (char *)0x0) {
    pcVar3 = (char *)nvram_get("logudp_port");
    if (pcVar3 != (char *)0x0) {
      iVar5 = strcmp(pcVar3,__s2);
      if (iVar5 == 0) goto LAB_0043d280;
    }
    local_30 = local_30 + 1;
    nvram_set("logudp_port",__s2);
  }
LAB_0043d280:
  if (__src == (char *)0x0) {
    local_cf8[0] = ' ';
    local_cf8[1] = '\0';
  }
  else {
    strcpy(local_cf8,__src);
  }
  puVar6 = &dbsrv_en_all;
  iVar5 = 3;
  do {
    iVar5 = iVar5 + -1;
    *puVar6 = 0;
    puVar6 = puVar6 + 3;
  } while (-1 < iVar5);
  iVar5 = split_string(local_cf8,0x2c,local_4f8,200);
  iVar10 = 0;
  if (0 < iVar5) {
    puVar6 = local_4f8;
    do {
      iVar7 = split_string(*puVar6,0x3b,local_48,4);
      pcVar3 = local_48[0];
      if (1 < iVar7) {
        iVar7 = 1;
        puVar2 = &dbsrv_en_all;
        do {
          iVar8 = strcmp(pcVar3,(char *)puVar2[4]);
          iVar9 = iVar7 << 1;
          if (iVar8 == 0) {
            bVar1 = iVar7 < 4;
            goto LAB_0043d348;
          }
          iVar7 = iVar7 + 1;
          puVar2 = puVar2 + 3;
        } while (iVar7 < 4);
        iVar9 = iVar7 * 2;
        bVar1 = false;
LAB_0043d348:
        if (bVar1) {
          (&dbsrv_en_all)[iVar9 + iVar7] = 1;
        }
        else {
          (&dbsrv_en_all)[iVar9 + iVar7] = 0;
        }
      }
      iVar10 = iVar10 + 1;
      puVar6 = puVar6 + 1;
    } while (iVar10 < iVar5);
  }
  puVar6 = &dbsrv_en_all;
  iVar10 = 0;
  iVar5 = 3;
  do {
    iVar7 = sprintf(local_cf8 + iVar10,"%u<",*puVar6);
    iVar5 = iVar5 + -1;
    iVar10 = iVar10 + iVar7;
    puVar6 = puVar6 + 3;
  } while (-1 < iVar5);
  pcVar3 = (char *)nvram_get("dbsrv_en");
  if ((pcVar3 == (char *)0x0) || (iVar5 = strcmp(pcVar3,local_cf8), iVar5 != 0)) {
    nvram_set("dbsrv_en",local_cf8);
    local_30 = local_30 + 1;
  }
  if (local_30 == 0) {
    dbsrv_data(param_1);
    return;
  }
  jhl_parm_commit();
  killall("jhllog",0x11);
  dbsrv_data(param_1);
  return;
}

