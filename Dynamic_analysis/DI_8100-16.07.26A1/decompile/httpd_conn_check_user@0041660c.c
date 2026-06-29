/* 
 * Function: httpd_conn_check_user 
 * Address: 0x41660c 
 * Callers: 0x42a6fc(FUN_0042a6fc) 
 * Callees: 0x415a08(httpd_user_check), 0x4162bc(httpd_user_check_cookie) 
 */

void httpd_conn_check_user(int param_1)

{
  char cVar1;
  char *pcVar2;
  size_t sVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  char acStack_90 [128];
  
  if (*(char *)(param_1 + 0x1b) == '\0') {
    if ((*(uint *)(param_1 + 0x10) >> 9 & 1) == 0) {
      if (((*(uint *)(param_1 + 0x10) >> 0xb & 1) != 0) &&
         (pcVar2 = strstr(*(char **)(param_1 + 0x19284),"wys_userid="), pcVar2 != (char *)0x0)) {
        pcVar6 = strstr(pcVar2 + 0xb,"wys_passwd=");
        if (pcVar6 != (char *)0x0) {
          cVar1 = *pcVar6;
          pcVar6[-1] = '\0';
          pcVar5 = pcVar6 + 0xb;
          while (cVar1 != '\0') {
            if (cVar1 == ';') {
              *pcVar6 = '\0';
              break;
            }
            pcVar6 = pcVar6 + 1;
            cVar1 = *pcVar6;
          }
          iVar4 = httpd_user_check_cookie(param_1,pcVar2 + 0xb,pcVar5);
          if (0 < iVar4) {
            *(int *)(param_1 + 0x192c0) = iVar4;
            *(undefined1 *)(param_1 + 0x1b) = 1;
            return;
          }
        }
      }
    }
    else {
      pcVar6 = *(char **)(param_1 + 0x19274);
      pcVar2 = strstr(pcVar6,"Basic");
      if (pcVar2 != (char *)0x0) {
        pcVar6 = pcVar6 + 6;
        sVar3 = strlen(pcVar6);
        iVar4 = base64_decode(pcVar6,acStack_90,sVar3);
        acStack_90[iVar4] = '\0';
        pcVar2 = strchr(acStack_90,0x3a);
        if (pcVar2 != (char *)0x0) {
          *pcVar2 = '\0';
          pcVar2 = pcVar2 + 1;
        }
        iVar4 = httpd_user_check(param_1,acStack_90,pcVar2);
        if (0 < iVar4) {
          *(int *)(param_1 + 0x192c0) = iVar4;
          *(undefined1 *)(param_1 + 0x1b) = 1;
          return;
        }
      }
    }
    *(undefined1 *)(param_1 + 0x1b) = 3;
  }
  return;
}

