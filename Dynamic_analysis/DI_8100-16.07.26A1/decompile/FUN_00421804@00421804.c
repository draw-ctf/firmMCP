/* 
 * Function: FUN_00421804 
 * Address: 0x421804 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x413330(mem_malloc) 
 */

void FUN_00421804(int param_1)

{
  char *__s;
  char *pcVar1;
  int iVar2;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("portforward");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = " ";
    }
    iVar2 = sprintf(__s,"%s",pcVar1);
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffd;
    httpd_send_mime_file(param_1,"application/binary-file",__s,iVar2);
    return;
  }
  local_108 = 0xdece203a;
  local_fc = 0x21e6b4;
  local_10c = 0xedb4f6b3;
  local_104 = 0xd6b7a8b7;
  local_110 = 0xb3cdb5cf;
  local_100 = 0xdac4e4c5;
  httpd_cgi_ret(param_1,&local_110,0x17,4);
  return;
}

