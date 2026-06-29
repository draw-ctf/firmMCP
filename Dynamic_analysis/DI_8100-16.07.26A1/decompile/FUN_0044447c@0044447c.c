/* 
 * Function: FUN_0044447c 
 * Address: 0x44447c 
 * Callers:  
 * Callees: 0x444370(__webuser_alloc), 0x4443f0(__webuser_find) 
 */

void FUN_0044447c(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  char *pcVar5;
  char local_13d0 [5000];
  char *local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_34;
  
  jhl_parm_get("webusers",local_13d0,5000);
  if (local_13d0[0] == '\0') {
    return;
  }
  pcVar5 = local_13d0;
  while( true ) {
    pcVar1 = strchr(pcVar5,0x3c);
    if (pcVar1 != (char *)0x0) {
      *pcVar1 = '\0';
      pcVar1 = pcVar1 + 1;
    }
    iVar2 = split_string(pcVar5,0x7c,&local_48,6);
    if ((iVar2 == 6) && (iVar2 = __webuser_find(local_44), iVar2 == 0)) {
      puVar3 = (undefined4 *)__webuser_alloc();
      if (puVar3 == (undefined4 *)0x0) {
        return;
      }
      strncpy((char *)(puVar3 + 2),local_44,4);
      *puVar3 = webuser_list;
      *(undefined4 **)(webuser_list + 4) = puVar3;
      webuser_list = (undefined *)puVar3;
      puVar3[1] = &webuser_list;
      strncpy((char *)(puVar3 + 10),local_40,4);
      strncpy((char *)(puVar3 + 0x15),local_34,4);
      iVar2 = strcmp(local_48,"ON");
      pcVar5 = local_3c;
      if (iVar2 == 0) {
        *(undefined1 *)((int)puVar3 + 0x52) = 1;
      }
      else {
        *(undefined1 *)((int)puVar3 + 0x52) = 0;
      }
      iVar2 = strcmp(local_3c,"not");
      if (iVar2 == 0) {
        puVar3[0x12] = 0;
      }
      else {
        uVar4 = StrToIp(pcVar5);
        puVar3[0x12] = uVar4;
      }
      iVar2 = strcmp(local_38,"not");
      if (iVar2 == 0) {
        *(undefined1 *)((int)puVar3 + 0x53) = 0;
      }
      else {
        *(undefined1 *)((int)puVar3 + 0x53) = 1;
        StrToMac(local_38,puVar3 + 0x13);
      }
    }
    if (pcVar1 == (char *)0x0) break;
    pcVar5 = pcVar1;
    if (*pcVar1 == '\0') {
      return;
    }
  }
  return;
}

