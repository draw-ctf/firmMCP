/* 
 * Function: FUN_0041615c 
 * Address: 0x41615c 
 * Callers:  
 * Callees: 0x415a08(httpd_user_check), 0x415d38(httpd_send_realm), 0x415eb0(httpd_send_realm_admin) 
 */

undefined4 FUN_0041615c(int param_1)

{
  char *pcVar1;
  size_t sVar2;
  int iVar3;
  char *__s;
  code *pcVar4;
  char acStack_98 [128];
  
  if ((*(uint *)(param_1 + 0x10) >> 9 & 1) != 0) {
    __s = *(char **)(param_1 + 0x19274) + 6;
    pcVar1 = strstr(*(char **)(param_1 + 0x19274),"Basic");
    if (pcVar1 != (char *)0x0) {
      sVar2 = strlen(__s);
      iVar3 = base64_decode(__s,acStack_98,sVar2);
      acStack_98[iVar3] = '\0';
      pcVar1 = strchr(acStack_98,0x3a);
      if (pcVar1 != (char *)0x0) {
        *pcVar1 = '\0';
        pcVar1 = pcVar1 + 1;
      }
      iVar3 = httpd_user_check(param_1,acStack_98,pcVar1);
      pcVar4 = httpd_send_realm_admin;
      if (iVar3 < 0) {
        *(undefined1 *)(param_1 + 0x1b) = 3;
        goto LAB_00416280;
      }
      if (iVar3 != 0) {
        *(int *)(param_1 + 0x192c0) = iVar3;
        *(undefined1 *)(param_1 + 0x1b) = 1;
        return 0;
      }
    }
  }
  pcVar4 = httpd_send_realm;
  *(undefined1 *)(param_1 + 0x1b) = 3;
LAB_00416280:
  (*pcVar4)(param_1);
  return 0xffffffff;
}

