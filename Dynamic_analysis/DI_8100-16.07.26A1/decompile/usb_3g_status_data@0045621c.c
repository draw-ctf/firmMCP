/* 
 * Function: usb_3g_status_data 
 * Address: 0x45621c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void usb_3g_status_data(undefined4 param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  ssize_t sVar4;
  int iVar5;
  char *pcVar6;
  char local_68 [2];
  char local_66;
  char local_60 [4];
  char local_5c [4];
  char local_58 [2];
  char local_56;
  
  uVar1 = jhl_get_3g_iface();
  pcVar6 = "0.0.0.0";
  memset(local_60,0,0x40);
  puVar2 = (undefined1 *)mem_malloc(0x400);
  if (puVar2 == (undefined1 *)0x0) {
    local_68[0] = '{';
    local_68[1] = '}';
    local_66 = '\0';
    httpd_cgi_ret(param_1,local_68,2,4);
    return;
  }
  iVar3 = open("/var/3gstatus",0);
  if (-1 < iVar3) {
    sVar4 = read(iVar3,local_60,0x40);
    close(iVar3);
    if (7 < sVar4) {
      local_60[sVar4] = '\0';
      puVar2[1] = 0;
      *puVar2 = 0x7b;
      iVar3 = sprintf(puVar2 + 1,"\"usb_3g_status\":\"%s\"",local_60);
      iVar5 = jhl_check_wanup(uVar1);
      goto joined_r0x00456434;
    }
  }
  local_60[0] = 'D';
  local_60[1] = 'i';
  local_60[2] = 's';
  local_60[3] = 'c';
  local_58[0] = 'c';
  local_58[1] = 't';
  local_56 = '\0';
  local_5c[0] = 'o';
  local_5c[1] = 'n';
  local_5c[2] = 'n';
  local_5c[3] = 'e';
  puVar2[1] = 0;
  *puVar2 = 0x7b;
  iVar3 = sprintf(puVar2 + 1,"\"usb_3g_status\":\"%s\"",local_60);
  iVar5 = jhl_check_wanup(uVar1);
joined_r0x00456434:
  if (iVar5 != 0) {
    uVar1 = jhl_nvget("ppp_get_ip",uVar1);
    pcVar6 = (char *)nvram_get(uVar1);
  }
  iVar5 = sprintf(puVar2 + iVar3 + 1,",\"ip\":\"%s\"",pcVar6);
  iVar5 = iVar3 + 1 + iVar5;
  puVar2[iVar5] = 0x7d;
  (puVar2 + iVar5)[1] = 0;
  httpd_cgi_ret(param_1,puVar2,iVar5 + 1,8);
  return;
}

