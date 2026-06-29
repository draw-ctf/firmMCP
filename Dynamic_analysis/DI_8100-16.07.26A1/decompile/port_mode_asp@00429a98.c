/* 
 * Function: port_mode_asp 
 * Address: 0x429a98 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x42987c(port_mode_data) 
 */

void port_mode_asp(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 local_270 [4];
  undefined4 local_260;
  undefined1 local_25c;
  char *local_78;
  char *local_74;
  char local_68 [64];
  
  pcVar1 = (char *)httpd_get_parm(param_1,"mod_vid");
  iVar5 = 0;
  iVar6 = -1;
  if (pcVar1 != (char *)0x0) {
    iVar6 = atoi(pcVar1);
  }
  memset(local_270,0,500);
  pcVar1 = (char *)httpd_get_parm(param_1,"all");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = local_68;
    builtin_strncpy(local_68,"0|0>1|0>2|0>3|0>4|0>",0x15);
  }
  if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
LAB_00429c08:
  }
  else {
    do {
      pcVar2 = strchr(pcVar1,0x3e);
      if (pcVar2 != (char *)0x0) {
        *pcVar2 = '\0';
        pcVar2 = pcVar2 + 1;
      }
      iVar3 = split_string(pcVar1,0x7c,&local_78,2);
      pcVar1 = local_78;
      if (iVar3 == 2) {
        if ((iVar6 == -1) || (iVar3 = atoi(local_78), iVar3 == iVar6)) {
          iVar3 = atoi(pcVar1);
          iVar4 = atoi(local_74);
          set_link_status_by_id(iVar3,iVar4);
          pcVar1 = local_78;
        }
        iVar3 = sprintf((char *)((int)local_270 + iVar5),"%s|%s>",pcVar1,local_74);
        iVar5 = iVar5 + iVar3;
        if (pcVar2 == (char *)0x0) goto LAB_00429c08;
      }
      else if (pcVar2 == (char *)0x0) break;
      pcVar1 = pcVar2;
    } while (*pcVar2 != '\0');
  }
  if ((char)local_270[0] == '\0') {
    local_270[0] = 0x3e307c30;
    local_25c = 0;
    local_270[1] = 0x3e307c31;
    local_270[2] = 0x3e307c32;
    local_270[3] = 0x3e307c33;
    local_260 = 0x3e307c34;
  }
  nvram_set("port_mode",local_270);
  jhl_parm_commit();
  port_mode_data(param_1);
  return;
}

