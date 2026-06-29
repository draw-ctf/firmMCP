/* 
 * Function: flow_warn_data 
 * Address: 0x44bf5c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

/* WARNING: Removing unreachable block (ram,0x0044c0f4) */

void flow_warn_data(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  tm *ptVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char acStack_8e8 [1024];
  undefined1 auStack_4e8 [16];
  int local_4d8;
  int local_4d0;
  char acStack_478 [1020];
  undefined4 uStack_7c;
  undefined1 auStack_78 [56];
  undefined1 auStack_40 [8];
  undefined4 local_38;
  undefined4 local_34;
  time_t atStack_20 [2];
  
  memset(acStack_478,0,0x400);
  memset(auStack_4e8,0,0x70);
  iVar7 = 0;
  iVar6 = 0;
  iVar1 = jhl_get_3g_iface();
  if (-1 < iVar1) {
    uVar2 = jhl_nvget("wan_name",iVar1);
    pcVar3 = (char *)nvram_get(uVar2);
    if ((pcVar3 != (char *)0x0) && (*pcVar3 != '\0')) {
      if_read_stats(pcVar3,auStack_4e8,1);
    }
  }
  time(atStack_20);
  ptVar4 = gmtime(atStack_20);
  iVar1 = ptVar4->tm_mon;
  if (((ptVar4->tm_year + 0x76c < 0x7d1) &&
      (pcVar3 = (char *)nvram_get("g3_conn_bytes"), pcVar3 != (char *)0x0)) && (*pcVar3 != '\0')) {
    strncpy(acStack_478,pcVar3,0x400);
    iVar5 = split_string(acStack_478,0x3c,auStack_78,0xc);
    if ((iVar5 == 0xc) &&
       (iVar1 = split_string((&uStack_7c)[iVar1 + 1],0x7c,auStack_40,5), iVar1 == 5)) {
      iVar7 = J_atoi(local_38);
      iVar6 = J_atoi(local_34);
    }
  }
  iVar1 = sprintf(acStack_8e8,"{use:%lu}",iVar7 + iVar6 + local_4d8 + local_4d0);
  httpd_cgi_ret(param_1,acStack_8e8,iVar1,4);
  return;
}

