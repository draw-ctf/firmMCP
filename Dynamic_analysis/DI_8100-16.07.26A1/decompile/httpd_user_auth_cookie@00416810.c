/* 
 * Function: httpd_user_auth_cookie 
 * Address: 0x416810 
 * Callers: 0x40dfd4(httpd_check_user) 
 * Callees: 0x4162bc(httpd_user_check_cookie), 0x4167d8(httpd_send_login_html) 
 */

undefined4 httpd_user_auth_cookie(int param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char *pcVar5;
  
  if (((*(uint *)(param_1 + 0x10) >> 0xb & 1) != 0) &&
     (pcVar2 = strstr(*(char **)(param_1 + 0x19284),"wys_userid="), pcVar2 != (char *)0x0)) {
    pcVar3 = strstr(pcVar2 + 0xb,"wys_passwd=");
    if (pcVar3 != (char *)0x0) {
      pcVar5 = pcVar3 + 0xb;
      pcVar3[-1] = '\0';
      cVar1 = *pcVar5;
      pcVar3 = pcVar5;
      while (cVar1 != '\0') {
        if (cVar1 == ';') {
          *pcVar3 = '\0';
          break;
        }
        pcVar3 = pcVar3 + 1;
        cVar1 = *pcVar3;
      }
      iVar4 = httpd_user_check_cookie(param_1,pcVar2 + 0xb,pcVar5);
      if ((-1 < iVar4) && (iVar4 != 0)) {
        *(int *)(param_1 + 0x192c0) = iVar4;
        *(undefined1 *)(param_1 + 0x1b) = 1;
        return 0;
      }
    }
  }
  *(undefined1 *)(param_1 + 0x1b) = 3;
  httpd_send_login_html(param_1);
  return 0xffffffff;
}

