/* 
 * Function: httpd_file_ext_init 
 * Address: 0x482d60 
 * Callers: 0x412ce4(mem_init_fun) 
 * Callees: 0x416f74(httpd_file_ext_add) 
 */

undefined4 httpd_file_ext_init(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  uVar2 = 0;
  puVar1 = __httpd_cgi_all_fun;
  do {
    uVar2 = uVar2 + 1;
    if (*(int *)(puVar1 + 0xc) == 0) {
      return 0;
    }
    httpd_file_ext_add(puVar1);
    puVar1 = puVar1 + 0x14;
  } while (uVar2 < 0x2008);
  return 0;
}

