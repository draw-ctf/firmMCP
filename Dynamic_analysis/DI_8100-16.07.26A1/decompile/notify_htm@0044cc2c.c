/* 
 * Function: notify_htm 
 * Address: 0x44cc2c 
 * Callers:  
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

void notify_htm(undefined4 param_1)

{
  char *__s1;
  int iVar1;
  int iVar2;
  size_t sVar3;
  char *pcVar4;
  code *UNRECOVERED_JUMPTABLE;
  
  pcVar4 = "text/html";
  __s1 = (char *)nvram_get("notify_htm");
  if (__s1 != (char *)0x0) {
    iVar1 = strcmp(__s1,"usb");
    if (iVar1 == 0) {
      iVar1 = mem_malloc(0x100000);
      if (iVar1 != 0) {
        iVar2 = read_tg_html_from_usb(iVar1,0x100000,"notifyfile");
        if (3 < iVar2) {
                    /* WARNING: Could not recover jumptable at 0x0044cd4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          httpd_send_mime_file(param_1);
          return;
        }
        mem_free(iVar1,"text/html",iVar1,iVar2);
      }
    }
    else if (*__s1 != '\0') {
      sVar3 = strlen(__s1);
      UNRECOVERED_JUMPTABLE = httpd_send_html_file;
      if (3 < sVar3) goto LAB_0044cccc;
    }
  }
  UNRECOVERED_JUMPTABLE = httpd_cgi_ret;
  pcVar4 = "/notify_org.htm";
  __s1 = (char *)0x0;
  sVar3 = 2;
LAB_0044cccc:
                    /* WARNING: Could not recover jumptable at 0x0044ccd8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(param_1,pcVar4,__s1,sVar3);
  return;
}

