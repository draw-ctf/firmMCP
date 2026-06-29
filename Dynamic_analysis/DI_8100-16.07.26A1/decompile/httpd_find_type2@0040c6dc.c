/* 
 * Function: httpd_find_type2 
 * Address: 0x40c6dc 
 * Callers: 0x40e9d0(httpd_send_big_file) 
 * Callees: 0x416ea0(get_name_hash) 
 */

char * httpd_find_type2(char *param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  
  pcVar1 = strchr(param_1,0x3f);
  if (pcVar1 != (char *)0x0) {
    *pcVar1 = '\0';
  }
  pcVar2 = strrchr(param_1,0x2e);
  if (pcVar2 != (char *)0x0) {
    iVar3 = get_name_hash(pcVar2 + 1);
    for (puVar4 = (undefined4 *)(&file_type2_str_hash)[iVar3]; puVar4 != (undefined4 *)0x0;
        puVar4 = (undefined4 *)*puVar4) {
      iVar3 = strcmp((char *)puVar4[-2],pcVar2 + 1);
      if (iVar3 == 0) {
        if (pcVar1 != (char *)0x0) {
          *pcVar1 = '?';
        }
        return (char *)puVar4[-1];
      }
    }
  }
  if (pcVar1 != (char *)0x0) {
    *pcVar1 = '?';
  }
  return "application/octet-stream";
}

