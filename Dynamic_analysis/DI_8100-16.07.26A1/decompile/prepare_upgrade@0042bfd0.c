/* 
 * Function: prepare_upgrade 
 * Address: 0x42bfd0 
 * Callers: 0x42da50(upfile_cgi), 0x440f58(restore_usb_cgi), 0x442408(restore_cgi), 0x4426c0(defaults_asp_timer_fun) 
 * Callees: 0x4178b0(exec_service) 
 */

void prepare_upgrade(void)

{
  char *__s1;
  int iVar1;
  int iVar2;
  
  exec_service("upgrade-start");
  iVar2 = 0x1e;
  do {
    iVar2 = iVar2 + -1;
    sleep(1);
    __s1 = (char *)nvram_get("action_service");
    if (__s1 != (char *)0x0) {
      iVar1 = strcmp(__s1,"");
      if (iVar1 == 0) break;
    }
  } while (0 < iVar2);
  sync();
  return;
}

