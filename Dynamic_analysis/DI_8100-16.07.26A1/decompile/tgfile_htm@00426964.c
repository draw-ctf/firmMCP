/* 
 * Function: tgfile_htm 
 * Address: 0x426964 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40dd80(httpd_send_info), 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

undefined4 tgfile_htm(int param_1)

{
  int iVar1;
  char *__s1;
  size_t sVar2;
  undefined4 uVar3;
  int iVar4;
  char acStack_90 [128];
  
  iVar1 = httpd_get_parm(param_1,&DAT_00580a00);
  if (iVar1 != 0) {
    sprintf(acStack_90,"notify_htm_%s",iVar1);
    __s1 = (char *)nvram_get(acStack_90);
    if (__s1 != (char *)0x0) {
      iVar1 = strcmp(__s1,"usb");
      if (iVar1 == 0) {
        iVar1 = mem_malloc(0x100000);
        if (iVar1 != 0) {
          iVar4 = read_tg_html_from_usb(iVar1,0x100000,acStack_90);
          if (3 < iVar4) {
            uVar3 = httpd_send_mime_file(param_1,"text/html",iVar1);
            return uVar3;
          }
          mem_free(iVar1);
        }
      }
      else if ((*__s1 != '\0') && (sVar2 = strlen(__s1), 3 < sVar2)) {
        uVar3 = httpd_cgi_ret(param_1,__s1,sVar2,4);
        return uVar3;
      }
    }
  }
  httpd_send_info(param_1,httpd_not_found,*(undefined4 *)(param_1 + 0x1c));
  return 0;
}

