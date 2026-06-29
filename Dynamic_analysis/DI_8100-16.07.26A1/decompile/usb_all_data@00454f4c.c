/* 
 * Function: usb_all_data 
 * Address: 0x454f4c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void usb_all_data(undefined4 param_1)

{
  char *__s;
  FILE *__stream;
  char *pcVar1;
  char *pcVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  size_t sVar8;
  int iVar9;
  char *pcVar10;
  undefined4 uVar11;
  char local_2b8 [4];
  char local_2b4 [4];
  char local_2b0 [4];
  char local_2ac [4];
  char local_2a8 [4];
  char local_2a4 [4];
  char local_2a0;
  char acStack_250 [8];
  byte local_248;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  char acStack_138 [8];
  byte local_130;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30 [2];
  
  memset(acStack_250,0,0x100);
  local_150 = 0;
  local_14c = 0;
  local_148 = 0;
  local_144 = 0;
  local_140 = 0;
  local_13c = 0;
  memset(acStack_138,0,0x100);
  local_30[0] = 0;
  local_38 = 0;
  local_34 = 0;
  __s = (char *)mem_malloc(0x2800);
  iVar9 = 0;
  uVar11 = 0;
  if (__s == (char *)0x0) {
    local_2b8[0] = '{';
    local_2b8[1] = '\"';
    local_2b8[2] = 'e';
    local_2b8[3] = 'r';
    local_2b4[0] = 'r';
    local_2b4[1] = '\"';
    local_2b4[2] = ':';
    local_2b4[3] = '\"';
    local_2ac[0] = 'm';
    local_2ac[1] = 'a';
    local_2ac[2] = 'l';
    local_2ac[3] = 'l';
    local_2a0 = '\0';
    local_2b0[0] = 'm';
    local_2b0[1] = 'e';
    local_2b0[2] = 'm';
    local_2b0[3] = '_';
    local_2a8[0] = 'o';
    local_2a8[1] = 'c';
    local_2a8[2] = ' ';
    local_2a8[3] = 'e';
    local_2a4[0] = 'r';
    local_2a4[1] = 'r';
    local_2a4[2] = '\"';
    local_2a4[3] = '}';
    httpd_cgi_ret(param_1,local_2b8,0x18,4);
    return;
  }
  jhl_system("df > /tmp/df_file");
  __stream = fopen("/tmp/df_file","r");
  if (__stream != (FILE *)0x0) {
    fgets(acStack_250,0x100,__stream);
    memset(acStack_250,0,0x100);
    while (pcVar1 = fgets(acStack_250,0x100,__stream), pcVar1 != (char *)0x0) {
      pcVar1 = strstr(acStack_250,"/dev/sd");
      if ((pcVar1 != (char *)0x0) && ((iVar9 = iVar9 + 1, iVar9 == 1 || (local_248 < local_130)))) {
        memset(acStack_138,0,0x100);
        strcpy(acStack_138,acStack_250);
      }
      memset(acStack_250,0,0x100);
    }
    fclose(__stream);
    if (0 < iVar9) {
      sscanf(acStack_138,"%s %lu %lu %lu",&local_150,local_30,&local_38,&local_34);
      uVar11 = 1;
      pcVar1 = (char *)nvram_get("http_lanport");
      goto joined_r0x00455338;
    }
  }
  pcVar1 = (char *)nvram_get("http_lanport");
joined_r0x00455338:
  if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
    pcVar1 = "80";
  }
  pcVar2 = (char *)nvram_get("tggl_port");
  pcVar10 = pcVar1;
  if (((pcVar2 != (char *)0x0) && (*pcVar2 != '\0')) &&
     (iVar9 = J_ato10(pcVar2), pcVar10 = pcVar2, 0xfffe < iVar9 - 1U)) {
    pcVar10 = pcVar1;
  }
  uVar3 = jhl_nv_get_def("usb_share_enable");
  uVar4 = nvram_get("lan_ipaddr");
  uVar5 = jhl_nv_get_def("usb_passwd");
  uVar6 = jhl_nv_get_def("usb_username");
  iVar7 = sprintf(__s,
                  "{\"status\":%d,\"share_enable\":\"%s\",\"lan_ipaddr\":\"%s\",\"http_lanport\":\"%s\",\"passwd\":\"%s\",\"name\":\"%s\",\"info\":[{\"disk_name\":\"%s\",\"all_capacity\":\"%lu\",\"used\":\"%lu\",\"free\":\"%lu\"}],\"usb_more\":\"0\""
                  ,uVar11,uVar3,uVar4,pcVar10,uVar5,uVar6,&local_150,local_30[0],local_38,local_34);
  sVar8 = -iVar7 + 0x2800;
  iVar9 = snprintf(__s + iVar7,sVar8,",\"usb_3g\":\"%d\"",0);
  if ((int)sVar8 <= iVar9) {
    iVar9 = -iVar7 + 0x27ff;
  }
  iVar7 = iVar7 + iVar9;
  sVar8 = -iVar7 + 0x2800;
  iVar9 = snprintf(__s + iVar7,sVar8,"}");
  if ((int)sVar8 <= iVar9) {
    iVar9 = -iVar7 + 0x27ff;
  }
  httpd_cgi_ret(param_1,__s,iVar7 + iVar9,8);
  return;
}

