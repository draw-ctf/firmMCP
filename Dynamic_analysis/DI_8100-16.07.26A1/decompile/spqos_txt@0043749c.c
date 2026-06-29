/* 
 * Function: spqos_txt 
 * Address: 0x43749c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x413330(mem_malloc) 
 */

void spqos_txt(undefined4 param_1,int param_2)

{
  char *__s;
  char *pcVar1;
  int iVar2;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  char local_28 [16];
  
  local_28[0] = '\0';
  local_28[1] = '\0';
  local_28[2] = '\0';
  local_28[3] = '\0';
  local_28[4] = '\0';
  local_28[5] = '\0';
  local_28[6] = '\0';
  local_28[7] = '\0';
  local_28[8] = '\0';
  local_28[9] = '\0';
  local_28[10] = '\0';
  local_28[0xb] = '\0';
  local_28[0xc] = '\0';
  local_28[0xd] = '\0';
  local_28[0xe] = '\0';
  local_28[0xf] = '\0';
  snprintf(local_28,0x10,"sqos_%s",param_1);
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get(local_28);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = " ";
    }
    iVar2 = sprintf(__s,"%s%s",param_1,pcVar1);
    *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) & 0xfffffffd;
    httpd_send_mime_file(param_2,"application/binary-file",__s,iVar2);
    return;
  }
  local_120 = 0xdece203a;
  local_114 = 0x21e6b4;
  local_124 = 0xedb4f6b3;
  local_11c = 0xd6b7a8b7;
  local_128 = 0xb3cdb5cf;
  local_118 = 0xdac4e4c5;
  httpd_cgi_ret(param_2,&local_128,0x17,4);
  return;
}

