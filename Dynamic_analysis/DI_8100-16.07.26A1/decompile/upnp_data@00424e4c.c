/* 
 * Function: upnp_data 
 * Address: 0x424e4c 
 * Callers:  
 * Callees: 0x424b04(upnp_data_send), 0x424d50(upnp_data_timeout) 
 */

undefined4 upnp_data(int param_1)

{
  char *__s1;
  int iVar1;
  code *pcVar2;
  
  unlink("/var/spool/upnp.js");
  __s1 = (char *)nvram_get("upnp_enable");
  if (__s1 != (char *)0x0) {
    iVar1 = strcmp(__s1,"1");
    if (iVar1 == 0) {
      iVar1 = killall(&DAT_00580824,0x11);
      pcVar2 = upnp_data_timeout;
      if (iVar1 == 0) {
        *(undefined4 *)(param_1 + 0x192b0) = 0;
        goto LAB_00424ed0;
      }
    }
  }
  pcVar2 = upnp_data_send;
LAB_00424ed0:
  (*pcVar2)(param_1);
  return 0;
}

